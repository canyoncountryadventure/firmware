#pragma once

// Strict, dependency-free parsers for the two CC01 on-demand Meshtastic DM
// replies. Never invent stage, temperature, or raw values when a reply fails.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "CcaPH1.h"

namespace cca_cc01_dm {

// PKI messages are presented to MeshModules on decoded channel 0, regardless
// of the channel index selected by the sender. Non-PKI DMs must be on the
// configured LongFast channel (1). Source and destination must still match.
inline bool isCc01Reply(uint32_t from, uint32_t to, uint32_t gateway,
                        uint8_t decodedChannel, bool pkiEncrypted)
{
    constexpr uint32_t CC01_NODE = 1695962694UL; // !65165646
    constexpr uint8_t LONGFAST_LOCAL_CHANNEL = 1;
    return from == CC01_NODE && to == gateway &&
           ((pkiEncrypted && decodedChannel == 0) ||
            (!pkiEncrypted && decodedChannel == LONGFAST_LOCAL_CHANNEL));
}

struct WaterReading {
    uint32_t distanceMm = 0;
    float stageFeet = 0;
};

struct HoboReading {
    float levelFeet = 0;
    float temperatureF = 0;
    int bleRssi = 0;
    char mac[18] = {};
};

inline bool parseWaterRead(const char *s, WaterReading &out)
{
    if (s == nullptr || std::strncmp(s, "WATER READ\n", 11) != 0)
        return false;
    const char *raw = std::strstr(s, "\nRaw: ");
    const char *stage = std::strstr(s, "\nStage: ");
    if (!raw || !stage || !std::strstr(stage, "\nSamples:"))
        return false;

    float rawFeet = 0;
    float stageFeet = 0;
    unsigned long mm = 0;
    if (std::sscanf(raw, "\nRaw: %f ft (%lu mm)", &rawFeet, &mm) != 2 ||
        std::sscanf(stage, "\nStage: %f ft", &stageFeet) != 1)
        return false;
    if (!std::isfinite(rawFeet) || !std::isfinite(stageFeet) ||
        rawFeet < 0 || rawFeet > 120 || mm == 0 || mm > 40000 ||
        stageFeet < -20 || stageFeet > 120 ||
        std::fabs(rawFeet - static_cast<float>(mm) / 304.8f) > 0.01f)
        return false;

    out.distanceMm = static_cast<uint32_t>(mm);
    out.stageFeet = stageFeet;
    return true;
}

// For the uncalibrated Castle Valley 2 only; do not relax the stream-stage parser.
inline bool parseRawDypRead(const char *s, WaterReading &out)
{
    if (!s || std::strncmp(s, "WATER READ\nRaw: ", 16) != 0 || !std::strstr(s,"\nSamples:") || !std::strstr(s,"\nStage: NOT CALIBRATED\n"))
        return false;
    float feet=0; unsigned long mm=0; int consumed=0;
    if (std::sscanf(s+16,"%f ft (%lu mm)%n",&feet,&mm,&consumed)!=2 ||
        !consumed || s[16+consumed]!='\n' || !std::isfinite(feet) ||
        feet<0 || mm==0 || mm>40000 || std::fabs(feet-static_cast<float>(mm)/304.8f)>0.01f)
        return false;
    out.distanceMm=static_cast<uint32_t>(mm);
    out.stageFeet=0;
    return true;
}

inline bool parseHoboRead(const char *s, HoboReading &out)
{
    if (s == nullptr || std::strncmp(s, "MX2001\nLogger: ", 15) != 0)
        return false;
    unsigned int mac[6] = {};
    int rssi = 0;
    float levelFeet = 0;
    float temperatureF = 0;
    const int count = std::sscanf(
        s,
        "MX2001\nLogger: %2x:%2x:%2x:%2x:%2x:%2x\nBLE: %d dBm\nLevel: %f ft\nTemp: %f F",
        &mac[0], &mac[1], &mac[2], &mac[3], &mac[4], &mac[5],
        &rssi, &levelFeet, &temperatureF);
    if (count != 9 || !std::isfinite(levelFeet) || !std::isfinite(temperatureF) ||
        levelFeet < -20 || levelFeet > 120 || temperatureF < -40 ||
        temperatureF > 180 || rssi < -127 || rssi > 20)
        return false;

    std::snprintf(out.mac, sizeof(out.mac), "%02X:%02X:%02X:%02X:%02X:%02X",
                  mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    out.bleRssi = rssi;
    out.levelFeet = levelFeet;
    out.temperatureF = temperatureF;
    return true;
}


struct HoboTemperatureReading {
    float temperatureF = 0;
    int bleRssi = 0;
    char mac[18] = {};
};

// Temperature-only HOBO MX2201/MX2203 READ reply. Never infer a
// groundwater level from a temperature-only logger.
inline bool parseHoboTemperatureRead(const char *s, HoboTemperatureReading &out)
{
    if (!s || (std::strncmp(s, "MX2201\nLogger: ", 15) != 0 &&
               std::strncmp(s, "MX2203\nLogger: ", 15) != 0))
        return false;
    unsigned int mac[6] = {};
    int rssi = 0;
    float temperatureF = 0;
    char suffix[2] = {};
    const int count = std::sscanf(
        s, "%*6[^\n]\nLogger: %2x:%2x:%2x:%2x:%2x:%2x\nBLE: %d dBm\nTemp: %f F%1c",
        &mac[0], &mac[1], &mac[2], &mac[3], &mac[4], &mac[5], &rssi, &temperatureF, &suffix[0]);
    // %1c is an optional model-specific " / <C>" suffix or terminator.
    if (count < 8 || !std::isfinite(temperatureF) ||
        temperatureF < -40 || temperatureF > 180 || rssi < -127 || rssi > 20)
        return false;
    std::snprintf(out.mac, sizeof(out.mac), "%02X:%02X:%02X:%02X:%02X:%02X",
                  mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    out.bleRssi = rssi;
    out.temperatureF = temperatureF;
    return true;
}

// Manual PH1 has no logger sequence; zero is a placeholder and the JSON
// source=heltec_dm distinguishes it from automatic sequence zero.
inline bool parsePhRead(const char *s,cca_ph1::Reading &out) {
    if(!s||std::strncmp(s,"MX2501\nLogger: ",15)!=0)return false;
    unsigned m[6]={};int rssi=0,used=0;float ph=0,tf=0,mv=0;
    int n=std::sscanf(s,"MX2501\nLogger: %2x:%2x:%2x:%2x:%2x:%2x\nBLE: %d dBm\npH: %f\nTemp: %f F\nElectrode: %f mV%n",
        &m[0],&m[1],&m[2],&m[3],&m[4],&m[5],&rssi,&ph,&tf,&mv,&used);
    if(n!=10||!used||s[used]!='\0'||rssi< -127||rssi>20||!std::isfinite(ph)||ph<0||ph>14||
       !std::isfinite(tf)||tf< -4||tf>140||!std::isfinite(mv)||mv< -512||mv>512)return false;
    bool nz=false,nf=false;cca_ph1::Reading v={};
    for(unsigned i=0;i<6;++i){v.mac[i]=uint8_t(m[i]);nz|=m[i]!=0;nf|=m[i]!=255;}
    if(!nz||!nf)return false;
    v.ph=ph;v.temperatureC=(tf-32.0f)*(5.0f/9.0f);v.electrodeMv=mv;
    out=v;return true;
}

struct AirReading { float c=0, rh=0; };
inline bool parseAirRead(const char *s, AirReading &out) {
    if(!s || std::strncmp(s,"AIR READ: ",10)!=0) return false;
    float c=0,f=0,rh=0;int used=0;
    if(std::sscanf(s,"AIR READ: %f C | %f F | RH %f%%%n",&c,&f,&rh,&used)!=3 ||
       !used || s[used]!='\0' || !std::isfinite(c)||!std::isfinite(f)||!std::isfinite(rh) ||
       c< -40||c>85||rh<0||rh>100||std::fabs(f-(c*1.8f+32))>0.05f) return false;
    out.c=c;out.rh=rh;return true;
}
} // namespace cca_cc01_dm
