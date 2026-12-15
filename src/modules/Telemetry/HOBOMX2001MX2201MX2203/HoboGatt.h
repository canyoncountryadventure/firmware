#pragma once
#include "HoboLink.h"
#include <ble.h>

namespace hobo_v13 {
// S140 packets are owned by the stack until its callback returns.
struct Gatt {
    ble_uuid_t service{}, characteristic{};
    Inbox<Event, 12> inbox;
    std::atomic<uint32_t> active{0};
    std::atomic<uint16_t> central{BLE_CONN_HANDLE_INVALID};
    std::atomic<bool> overflow{false};
    uint32_t sequence = 0;

    void capture(const ble_evt_t &raw, uint32_t now)
    {
        Event e;
        e.stamp = now;
        e.handle = raw.evt.common_evt.conn_handle;
        const auto type = raw.header.evt_id;
        if (type == BLE_GAP_EVT_CONNECTED) {
            const auto &peer = raw.evt.gap_evt.params.connected;
            if (peer.role != BLE_GAP_ROLE_CENTRAL)
                return;
            if (!++sequence)
                ++sequence;
            central = e.handle;
            active = sequence;
            e.epoch = sequence;
            e.kind = Event::Open;
            memcpy(e.bytes, peer.peer_addr.addr, 6);
        } else {
            if (e.handle != central.load() || !active.load())
                return;
            e.epoch = active.load();
            if (type == BLE_GAP_EVT_DISCONNECTED) {
                active = 0;
                central = BLE_CONN_HANDLE_INVALID;
                e.kind = Event::Close;
                e.first = raw.evt.gap_evt.params.disconnected.reason;
            } else if (!decode(raw, e)) {
                return;
            }
        }
        if (!inbox.push(e))
            overflow = true;
    }

    bool decode(const ble_evt_t &raw, Event &e) const
    {
        const auto &g = raw.evt.gattc_evt;
        switch (raw.header.evt_id) {
        case BLE_GATTC_EVT_PRIM_SRVC_DISC_RSP: {
            const auto &r = g.params.prim_srvc_disc_rsp;
            if (g.gatt_status == BLE_GATT_STATUS_SUCCESS && r.count && matches(r.services[0].uuid, service)) {
                e.kind = Event::Service;
                e.first = r.services[0].handle_range.start_handle;
                e.last = r.services[0].handle_range.end_handle;
            }
            break;
        }
        case BLE_GATTC_EVT_CHAR_DISC_RSP: {
            if (g.gatt_status != BLE_GATT_STATUS_SUCCESS)
                break;
            e.kind = Event::Characteristic;
            const auto &r = g.params.char_disc_rsp;
            for (unsigned i = 0; i < r.count; ++i) {
                const auto &c = r.chars[i];
                e.last = c.handle_value;
                if (matches(c.uuid, characteristic) && c.char_props.notify) {
                    e.first = c.handle_value;
                    break;
                }
            }
            break;
        }
        case BLE_GATTC_EVT_DESC_DISC_RSP: {
            if (g.gatt_status != BLE_GATT_STATUS_SUCCESS)
                break;
            e.kind = Event::Descriptor;
            const auto &r = g.params.desc_disc_rsp;
            for (unsigned i = 0; i < r.count; ++i) {
                const auto &d = r.descs[i];
                e.last = d.handle;
                if (d.uuid.type != BLE_UUID_TYPE_BLE)
                    continue;
                if (d.uuid.uuid == BLE_UUID_CHARACTERISTIC) {
                    e.kind = Event::Fault;
                    break;
                }
                if (d.uuid.uuid == BLE_UUID_DESCRIPTOR_CLIENT_CHAR_CONFIG) {
                    e.first = d.handle;
                    break;
                }
            }
            break;
        }
        case BLE_GATTC_EVT_WRITE_RSP:
            if (g.gatt_status == BLE_GATT_STATUS_SUCCESS) {
                e.kind = Event::Subscribed;
                e.first = g.params.write_rsp.handle;
            }
            break;
        case BLE_GATTC_EVT_HVX: {
            const auto &r = g.params.hvx;
            if (r.type != BLE_GATT_HVX_NOTIFICATION || !r.len || r.len > sizeof(e.bytes))
                return false;
            e.kind = Event::Data;
            e.first = r.handle;
            e.length = r.len;
            memcpy(e.bytes, r.data, r.len);
            break;
        }
        case BLE_GATTC_EVT_TIMEOUT:
            break;
        default:
            return false;
        }
        return true;
    }

    static bool matches(ble_uuid_t a, ble_uuid_t b) { return a.type == b.type && a.uuid == b.uuid; }

    uint32_t write(const Link &link, uint16_t handle, const uint8_t *data, uint16_t size, bool response) const
    {
        if (!handle || !link.epoch || link.epoch != active.load())
            return NRF_ERROR_INVALID_STATE;
        ble_gattc_write_params_t params{};
        params.write_op = response ? BLE_GATT_OP_WRITE_REQ : BLE_GATT_OP_WRITE_CMD;
        params.handle = handle;
        params.len = size;
        params.p_value = data;
        return sd_ble_gattc_write(link.handle, &params);
    }

    uint32_t advance(Link &link, uint32_t now) const
    {
        if (!link.epoch || link.epoch != active.load())
            return NRF_ERROR_INVALID_STATE;
        ble_gattc_handle_range_t range{link.cursor, link.end};
        static const uint8_t notifications[] = {1, 0};
        if (link.phase == Phase::Settle)
            link.phase = Phase::Service;
        uint32_t rc = NRF_ERROR_INVALID_STATE;
        switch (link.phase) {
        case Phase::Service:
            rc = sd_ble_gattc_primary_services_discover(link.handle, 1, &service);
            break;
        case Phase::Characteristic:
            rc = sd_ble_gattc_characteristics_discover(link.handle, &range);
            break;
        case Phase::Descriptor:
            rc = sd_ble_gattc_descriptors_discover(link.handle, &range);
            break;
        case Phase::Subscribe:
            rc = write(link, link.cccd, notifications, sizeof(notifications), true);
            break;
        default:
            return rc;
        }
        link.pending = rc == NRF_SUCCESS;
        link.next = now + 100;
        return rc;
    }
};
} // namespace hobo_v13
