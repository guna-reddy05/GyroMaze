# GyroMaze
This Gesture-Controlled Car uses an MPU6050 Gyroscope to translate hand tilts into movement. An ESP32 Controller sends UDP packets via Wi-Fi to an ESP32 Receiver configured as an Access Point. By tilting the IMU, the car moves Forward, Backward, Left, or Right, featuring a dead-zone to prevent accidental movement.
