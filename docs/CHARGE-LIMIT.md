# Wired charge limit — R26 (v3)

The common kernel sources implement the nabu charge-limit feature in all three variants. It is disabled at boot. The switch is volatile; it does not persist across reboot. It stops charging at 80% BMS SOC and resumes at 78%, using the driver's own NABU_SOC_LIMIT vote. It does not replace thermal protection or other charge-disable votes.

- SDP, CDP, DCP, Type-C, fixed PD and QC2 use SMB5.
- PPS requests a fixed 5 V profile and restores the input current previously limited for pump operation; QC3/3+ uses the existing SMB5 voltage reduction path, including HVDCP_3P5 steps.
- Do not assert the limit until the charger mode and pump-off state are confirmed. If confirmation fails, retry without asserting the limit. Disconnect, disable or resume threshold releases the vote.
- Wireless charging is not covered.

## Runtime interface

With privileged shell access (root on BK/BKS; a privileged system integration or recovery for no-root), use:

```sh
cat /sys/class/power_supply/battery/device/charge_limit_80
cat /sys/class/power_supply/battery/device/charge_limit_active
echo 1 > /sys/class/power_supply/battery/device/charge_limit_80
# Disable and restore ordinary charging:
echo 0 > /sys/class/power_supply/battery/device/charge_limit_80
```

The active attribute reports the driver's SMB5 vote, not measured battery bypass or proof of zero current. Negative values indicate unresolved state. Read battery capacity/status/current_now, USB present/online/voltage_now/input_current_now and bq2597x-standalone/charging_enabled before, during and after hold. PPS capability (pd_active=2) may remain reported while the selected profile is fixed. Test below/above both thresholds, unplug/replug, disabling, screen off, and sustained load. Verify that USB remains online, the battery does not charge or steadily discharge under stable supported load, and ordinary charging resumes. Use a known-good rollback image; a compile pass is not device validation.
