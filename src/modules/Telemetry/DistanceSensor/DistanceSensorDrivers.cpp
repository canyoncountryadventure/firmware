#include "configuration.h"

#if defined(DISTANCE_SENSOR_NODE) && defined(ARCH_NRF52)

#include "DistanceSensorDrivers.h"

#include <Wire.h>

namespace
{
static constexpr uint8_t SEN0590_ADDRESS = 0x74;
static constexpr uint8_t SEN0590_COMMAND_REGISTER = 0x10;
static constexpr uint8_t SEN0590_MEASURE_COMMAND = 0xB0;
static constexpr uint8_t SEN0590_DISTANCE_REGISTER = 0x02;
static constexpr uint32_t UART_FRAME_TIMEOUT_MS = 450;

DistanceReading makeReading(DistanceReadStatus status, uint32_t distanceMm = 0)
{
    DistanceReading r;
    r.status = status;
    r.distanceMm = distanceMm;
    r.measuredAtMs = millis();
    return r;
}
} // namespace

const char *distanceSensorTypeName(DistanceSensorType type)
{
    switch (type) {
    case DistanceSensorType::AUTO:
        return "AUTO";
    case DistanceSensorType::SEN0590:
        return "SEN0590";
    case DistanceSensorType::SEN0311_A02YYUW:
        return "SEN0311/A02YYUW";
    case DistanceSensorType::SEN0313_A01NYUB:
        return "SEN0313/A01NYUB";
    case DistanceSensorType::UART_GENERIC:
        return "UART-ULTRASONIC";
    case DistanceSensorType::MB7388:
        return "MB7388";
    case DistanceSensorType::DYP_A08_CONTROLLED:
        return "DYP-A08-CONTROLLED";
    default:
        return "NONE";
    }
}

const char *distanceReadStatusName(DistanceReadStatus status)
{
    switch (status) {
    case DistanceReadStatus::OK:
        return "OK";
    case DistanceReadStatus::NOT_READY:
        return "NOT_READY";
    case DistanceReadStatus::TIMEOUT:
        return "TIMEOUT";
    case DistanceReadStatus::BAD_FRAME:
        return "BAD_FRAME";
    case DistanceReadStatus::CHECKSUM_ERROR:
        return "CHECKSUM";
    case DistanceReadStatus::OUT_OF_RANGE:
        return "OUT_OF_RANGE";
    case DistanceReadStatus::IO_ERROR:
        return "IO_ERROR";
    default:
        return "NO_SENSOR";
    }
}

bool SEN0590DistanceDriver::probe()
{
    Wire.begin();
    Wire.beginTransmission(SEN0590_ADDRESS);
    return Wire.endTransmission() == 0;
}

bool SEN0590DistanceDriver::begin()
{
    Wire.begin();
    initialized = probe();
    return initialized;
}

DistanceReading SEN0590DistanceDriver::read()
{
    if (!initialized && !begin())
        return makeReading(DistanceReadStatus::NO_SENSOR);

    // DFRobot SEN0590 protocol: write 0xB0 to register 0x10, wait for the
    // measurement, then read the 16-bit big-endian distance from register 0x02.
    Wire.beginTransmission(SEN0590_ADDRESS);
    Wire.write(SEN0590_COMMAND_REGISTER);
    Wire.write(SEN0590_MEASURE_COMMAND);
    if (Wire.endTransmission() != 0)
        return makeReading(DistanceReadStatus::IO_ERROR);

    delay(50);

    Wire.beginTransmission(SEN0590_ADDRESS);
    Wire.write(SEN0590_DISTANCE_REGISTER);
    if (Wire.endTransmission(false) != 0)
        return makeReading(DistanceReadStatus::IO_ERROR);

    const uint8_t requested = 2;
    const uint8_t received = Wire.requestFrom(SEN0590_ADDRESS, requested);
    if (received != requested || Wire.available() < 2)
        return makeReading(DistanceReadStatus::TIMEOUT);

    const uint16_t raw = (static_cast<uint16_t>(Wire.read()) << 8) |
                         static_cast<uint16_t>(Wire.read());

    // DFRobot's reference implementation applies a +10 mm compensation.
    const uint32_t mm = static_cast<uint32_t>(raw) + 10U;
    if (mm < 20U || mm > 4000U)
        return makeReading(DistanceReadStatus::OUT_OF_RANGE, mm);

    return makeReading(DistanceReadStatus::OK, mm);
}

DFRobotUARTDistanceDriver::DFRobotUARTDistanceDriver(DistanceSensorType configuredType) : configuredType(configuredType) {}

void DFRobotUARTDistanceDriver::setType(DistanceSensorType type)
{
    configuredType = type;
    initialized = false;
}

bool DFRobotUARTDistanceDriver::begin()
{
    Serial1.begin(9600);
    initialized = true;
    return true;
}

const char *DFRobotUARTDistanceDriver::name() const
{
    return distanceSensorTypeName(configuredType);
}

uint32_t DFRobotUARTDistanceDriver::minimumMm() const
{
    switch (configuredType) {
    case DistanceSensorType::SEN0311_A02YYUW:
        return 30U;
    case DistanceSensorType::SEN0313_A01NYUB:
        return 280U;
    default:
        return 20U;
    }
}

uint32_t DFRobotUARTDistanceDriver::maximumMm() const
{
    switch (configuredType) {
    case DistanceSensorType::SEN0311_A02YYUW:
        return 4500U;
    case DistanceSensorType::SEN0313_A01NYUB:
        return 7500U;
    default:
        return 8000U;
    }
}

DistanceReading DFRobotUARTDistanceDriver::read()
{
    if (!initialized)
        begin();

    // These sensors stream continuously. Discard frames that accumulated while
    // the node was idle so READ/CAL/scheduled WATER samples use a fresh frame.
    for (int pending = Serial1.available(); pending > 0; --pending)
        Serial1.read();

    // The A02YYUW/A01NYUB family emits 4-byte frames continuously:
    // FF, distance_hi, distance_lo, checksum. Resynchronize on 0xFF and
    // validate checksum before accepting the first new frame after the flush.
    const uint32_t started = millis();
    uint8_t frame[4] = {};
    uint8_t index = 0;
    bool sawHeader = false;
    bool sawChecksumError = false;

    while ((millis() - started) < UART_FRAME_TIMEOUT_MS) {
        for (int pending = Serial1.available(); pending > 0; --pending) {
            const uint8_t b = static_cast<uint8_t>(Serial1.read());

            if (index == 0) {
                if (b != 0xFF)
                    continue;
                frame[0] = b;
                index = 1;
                sawHeader = true;
                continue;
            }

            frame[index++] = b;
            if (index < sizeof(frame))
                continue;

            const uint8_t checksum = static_cast<uint8_t>(frame[0] + frame[1] + frame[2]);
            if (checksum != frame[3]) {
                sawChecksumError = true;
                index = 0;
                continue;
            }

            const uint32_t mm = (static_cast<uint32_t>(frame[1]) << 8) |
                                static_cast<uint32_t>(frame[2]);
            if (mm < minimumMm() || mm > maximumMm())
                return makeReading(DistanceReadStatus::OUT_OF_RANGE, mm);

            return makeReading(DistanceReadStatus::OK, mm);
        }
        delay(1);
    }

    if (sawChecksumError)
        return makeReading(DistanceReadStatus::CHECKSUM_ERROR);
    if (sawHeader)
        return makeReading(DistanceReadStatus::BAD_FRAME);
    return makeReading(DistanceReadStatus::TIMEOUT);
}


// DYP A08ANYTB (UART Controlled) protocol, per manufacturer's A08 output manual.
// The sensor RX wants a 10 us - 2 ms low pulse with a falling edge. A single
// 0x00 byte at 9600 baud holds Serial1 TX low for ~938 us (start + 8 zero bits),
// then returns HIGH for the stop bit: one clean trigger without hijacking UART TX.
// Sensor TX responds 0xFF, high, low, checksum at 9600 baud. Do not use this
// driver for the A08 UART Auto product (ANYUB).
bool DYPA08ControlledDistanceDriver::begin()
{
    Serial1.begin(9600);
    initialized = true;
    lastTriggerMs = 0;
    return true;
}

DistanceReading DYPA08ControlledDistanceDriver::read()
{
    if (!initialized && !begin())
        return makeReading(DistanceReadStatus::IO_ERROR);

    // Manufacturer's A08A controlled mode requires >100 ms between triggers.
    // The caller normally schedules 200 ms, but protect other entry points too.
    const uint32_t now = millis();
    if (lastTriggerMs != 0 && (now - lastTriggerMs) < 150UL)
        return makeReading(DistanceReadStatus::NOT_READY);

    // Drop any older bytes before starting the new measurement.
    for (int pending = Serial1.available(); pending > 0; --pending)
        Serial1.read();
    Serial1.write(static_cast<uint8_t>(0x00));
    Serial1.flush();
    lastTriggerMs = millis();

    const uint32_t started = millis();
    uint8_t frame[4] = {};
    uint8_t index = 0;
    bool sawHeader = false;
    bool sawChecksumError = false;
    while ((millis() - started) < UART_FRAME_TIMEOUT_MS) {
        for (int pending = Serial1.available(); pending > 0; --pending) {
            const uint8_t b = static_cast<uint8_t>(Serial1.read());
            if (index == 0) {
                if (b != 0xFF)
                    continue;
                frame[0] = b;
                index = 1;
                sawHeader = true;
                continue;
            }
            frame[index++] = b;
            if (index < sizeof(frame))
                continue;
            const uint8_t expected = static_cast<uint8_t>(frame[0] + frame[1] + frame[2]);
            if (frame[3] != expected) {
                sawChecksumError = true;
                index = 0;
                continue;
            }
            const uint32_t mm = (static_cast<uint32_t>(frame[1]) << 8) | static_cast<uint32_t>(frame[2]);
            // A08A family: 25 cm to 8 m. 0 and over-range sentinel values are
            // invalid measurements and must not be forwarded as real stage.
            if (mm < 250U || mm > 8000U)
                return makeReading(DistanceReadStatus::OUT_OF_RANGE, mm);
            return makeReading(DistanceReadStatus::OK, mm);
        }
        delay(1);
    }
    if (sawChecksumError)
        return makeReading(DistanceReadStatus::CHECKSUM_ERROR);
    if (sawHeader)
        return makeReading(DistanceReadStatus::BAD_FRAME);
    return makeReading(DistanceReadStatus::TIMEOUT);
}

bool MaxBotixMB7388DistanceDriver::begin()
{
    Serial1.begin(9600);
    initialized = true;
    return true;
}

DistanceReading MaxBotixMB7388DistanceDriver::read()
{
    if (!initialized)
        begin();

    // The module drains RX while the sensor warms up. Discard any
    // final partial/stale bytes, then capture the next fresh MB7388 frame.
    for (int pending = Serial1.available(); pending > 0; --pending)
        Serial1.read();

    const uint32_t started = millis();
    char digits[5] = {};
    uint8_t digitCount = 0;
    bool inFrame = false;
    bool sawFrameStart = false;
    bool sawMalformedFrame = false;

    while ((millis() - started) < 3000UL) {
        for (int pending = Serial1.available(); pending > 0; --pending) {
            const char ch = static_cast<char>(Serial1.read());

            if (ch == 'R') {
                inFrame = true;
                sawFrameStart = true;
                digitCount = 0;
                continue;
            }

            if (!inFrame)
                continue;

            if (ch == '\r') {
                if (digitCount != 4) {
                    sawMalformedFrame = true;
                    inFrame = false;
                    digitCount = 0;
                    continue;
                }

                digits[4] = '\0';
                const uint32_t mm = static_cast<uint32_t>(strtoul(digits, nullptr, 10));
                if (mm < 500U || mm > 9999U)
                    return makeReading(DistanceReadStatus::OUT_OF_RANGE, mm);

                return makeReading(DistanceReadStatus::OK, mm);
            }

            if (ch == '\n')
                continue;

            if (ch < '0' || ch > '9' || digitCount >= 4) {
                sawMalformedFrame = true;
                inFrame = false;
                digitCount = 0;
                continue;
            }

            digits[digitCount++] = ch;
        }
        delay(1);
    }

    if (sawMalformedFrame || sawFrameStart)
        return makeReading(DistanceReadStatus::BAD_FRAME);
    return makeReading(DistanceReadStatus::TIMEOUT);
}

#endif
