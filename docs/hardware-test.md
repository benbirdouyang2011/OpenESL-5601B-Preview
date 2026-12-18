# Physical acceptance gates / 实机验收清单

No new target build or physical tests completed for V09-dev. Do not flash the host executable.

- Identify flex cable/controller and trace board signals with target unpowered.
- Verify programmer voltage, target supply and reset wiring; see [five-wire guide](../hardware/programmer.md).
- Read device ID, preserve recoverable original firmware and device-specific calibration/configuration before erasing. Do not erase a device if recovery is not established.
- Build and link the validated target adaptation; inspect memory usage and actual power conditions.
- Validate BLE advertising and data transfer without display; then black/white/red patterns, orientation, timeout and power-down, using confirmed electrical specifications.
- Verify clock synchronization, refresh schedule, measured battery/temperature, image transfer, disconnect/reset recovery and standby current.
- Only after passing the gates, publish one flashable image with build, numbering and recovery instructions.

当前仅完成电脑端测试。先核实硬件与供电，保留可恢复备份，再进行目标编译、蓝牙通信、三色显示、时钟、断线恢复及功耗测试。所有验收通过后再发布烧录文件。
