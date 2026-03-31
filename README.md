# TollWatch

Live Hong Kong harbour crossing toll prices — always visible, no fuss.

Covers **CHT** (Cross-Harbour / 紅隧), **EHC** (Eastern / 東隧), **WHC** (Western / 西隧) under the dynamic toll scheme.

---

## Two builds, one goal

| Folder | What | Status |
|--------|------|--------|
| [`esp32/`](esp32/) | Standalone e-ink display powered by ESP32. Mount on dash, no phone needed. | Ready to flash |
| [`ios/`](ios/) | iOS app with Lock Screen widget + Live Activity. Visible alongside CarPlay Maps. | Planned |

---

## Data source

Both builds use the same HKeMobility API from the Transport Department:

```
GET https://www.hkemobility.gov.hk/api/drss/toll/rate
    ?tunnel=<cht|ehc|whc>&vehicleType=all&date=YYYY-MM-DD+HH:MM
```

Returns private car toll in HKD, updated dynamically by time of day.
