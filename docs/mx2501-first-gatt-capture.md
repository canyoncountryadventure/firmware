# Physical MX2501 GATT capture — 2026-12-01

Operator nRF Connect log, 20-second configured logging interval. BLE advertised name MX2500 (family name; operator identifies hardware as MX2501). Connection succeeds without bonding. Service 65e16e4f-ed4e-4641-ac49-83ccbce6cbcf; command/notification characteristic 65e16f4f-ed4e-4641-ac49-83ccbce6cbcf. CCCD 0100 enables notifications.

12:05:08.233 INIT write: 01 01 04 05 1C 01 00
12:05:08.267 notification: 01 01 02 05 1C 00 05 1C 00 00 00 00 00 00 00 00 00 00 00 00

12:05:48.484 NEWREAD64 write: 01 01 08 04 04 00 00 00 00 00 00
12:05:48.512 fragment 1: 01 02 04 04 00 04 04 00 00 08 E2 00 00 A8 63 40 7F C4 8D 00
12:05:48.514 fragment 2: 02 04 00 00 00 D8 00 00 00 00 00 00 00 00 00 00 00 00 00 00

Candidate interpretation, zero-based offsets within each notification:
- Fragment 1 bytes 7–10, big-endian uint32 2274: SDK default temperature transfer 19.55537888 C (67.19968198 F).
- Fragment 1 bytes 11–14, big-endian uint32 43107: SDK voltage transfer +161.55180517 mV.
- Fragment 1 bytes 15–18, big-endian float32 3.9963715076 pH.
- Fragment 2 bytes 2–5, candidate big-endian uint32 216 for fourth channel; battery conversion and fragment framing not confirmed.

The pH candidate is slightly below 4.00 and should not be rounded or clipped internally. No simultaneous HOBOconnect reference reading supplied yet. Channel interpretation is provisional pending multiple physical comparisons, not a validated decoder. GATT byte order differs from the observed manufacturer advertisement payload.

Earlier connections terminated by peer (status 19) roughly 60 seconds after connection when idle. Final connection ended 12:06:48.965, about 60.45 seconds after NEWREAD64. The write failure at 12:04:38.986 occurred after a prior disconnect at 12:04:36.081; not evidence of command rejection.

Next: reconnect, subscribe, INIT, request STATUS (01 01 08 04 05 00 00 00 00 00 00); capture two complete responses separated by at least 20 seconds. Compare readings with HOBOconnect. No production code modified.


## HOBOconnect reference and STATUS capture

HOBOconnect scanner screenshot at 12:08 identifies MX2501 serial 22529583, logging, pH 4.00, 69.73 F, 161.96 mV. Earlier 12:05 decoded GATT read: pH 3.9963715 (rounds to 4.00), 67.20 F, 161.55 mV. Non-simultaneous comparison; not a temperature/voltage accuracy validation.

STATUS command: 01 01 08 04 05 00 00 00 00 00 00

12:11:17.314 fragment 1: 01 02 04 05 00 04 05 32 00 00 10 A9 00 14 00 00 00 00 00 00
12:11:17.315 fragment 2: 02 0E 00 26 00 00 10 00 03 FF FF FF FF 00 00 00 00 00 00 00
12:11:39.544 fragment 1: 01 02 04 05 00 04 05 32 00 00 10 AD 00 14 00 00 00 00 00 00
12:11:39.544 fragment 2: 02 0E 00 26 00 00 10 00 03 FF FF FF FF 00 00 00 00 00 00 00

First-fragment offsets 8–11 BE pointer (4265 -> 4269) and 12–13 BE interval (20 s) exactly match the existing RAK-HOBO-Safe-v5 notifyCallback STATUS parser. Delta +4 in 22.230 seconds consistent with one record; confirm stride over more intervals if needed. Existing scheduler compares pointer changes, not a fixed stride. Byte 7 status 0x32 unchanged; second-fragment semantics not decoded and not required by existing pointer parser.

Next: obtain another paired NEWREAD64 and near-simultaneous app reference at a different pH, then implement isolated model identification and two-fragment parser with timeout/reset and regression fixtures before field testing. No production firmware changed.


## Second physical NEWREAD64 capture

12:13:34.955 without INIT after reconnect: 01 01 02 04 04 01 00 00 00 00 00 00 00 00 00 00 00 00 00 00. This is not measurement data; require INIT on reconnect.
12:14:13.250 INIT acknowledged.
12:14:24.500 fragment 1: 01 02 04 04 00 04 04 00 00 08 94 00 00 A8 2E 40 80 FB 50 00
12:14:24.501 fragment 2: 02 04 00 00 01 D8 00 00 00 00 00 00 00 00 00 00 00 00 00 00

Using existing candidate offsets: raw temperature 2196 => 21.4134457114 C / 70.5442022805 F; voltage raw 43054 => 160.7236548967 mV; pH float 4.0306777954. Fourth word 0x000001D8 (472), compared with 0x000000D8 (216) previously. Low byte D8 unchanged; upper byte changed. Do not interpret full word as battery percentage or voltage; potentially packed status flags, conversion unverified. Require near-simultaneous reference and second pH range before production acceptance.


## Near-time HOBOconnect comparison

12:15 HOBOconnect screenshot (serial 22529583, logging): pH 4.03, 70.47 F, 160.57 mV. Compare 12:14:24.500 GATT decoded pH 4.0306777954, 70.5442022805 F, 160.7236548967 mV. Displayed pH agrees; absolute differences 0.0742 F (0.0412 C) and 0.1537 mV. Measurements are separated in time and do not establish absolute sensor accuracy, but support the channel layout and recovered default transfer equations near pH 4. No empirical correction justified. Further pH range/temperature and firmware bench testing remain necessary. Fourth-channel conversion remains unverified.
