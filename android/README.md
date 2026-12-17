# 4WD Remote for Android

This companion app implements the new [serial protocol](../docs/protocol.md). It uses the paired-device list and Bluetooth Classic RFCOMM. It does not perform discovery, use location, access the network or receive acknowledgements from the vehicle. The phone displays the connection and local requests. Check the Nano's USB telemetry to confirm the actual receiver state.

## Build and pair

Use a JDK 17 installation, Bash, zip and the Android SDK with platform 34 or newer and matching build tools. Set ANDROID_HOME and run `bash android/build.sh` from the repository root. The APK appears under android/build. Each build creates a disposable signing key, so a prior test installation with a different key must be removed before installing a replacement. The [verification workflow](../.github/workflows/verify.yml) also builds a temporary test artifact on pushes.

1. Start with the Nano monitor target and the drive supply disconnected. Pair the HC-05 or HC-06 in Android Bluetooth settings using the module's own instructions. Finish discovery before connecting.
2. Open **4WD Remote**. On Android 12 or later allow Nearby devices access. Choose the paired radio by name and address. Only a Bluetooth Classic device offering serial port service will work.
3. Choose **Arm at neutral** and start a drag near the centre of the circle. Up requests forward motion, right commands a clockwise pivot. Diagonals combine the two.
4. Release to command zero. **STOP** repeatedly sends disarm frames until you request arming again. Leaving the application closes the socket. Receiver timeout then removes drive demand.
5. If telemetry reports LOST, press STOP and arm again at neutral. There is no automatic re-arm. After a disconnection, reconnect deliberately.

Do not rely on a phone button as the only means of stopping the vehicle. Use the accessible physical disconnect. Phone compatibility, radio range and real latency require a bench test.

[Android Bluetooth permissions](https://developer.android.com/develop/connectivity/bluetooth/bt-permissions) · [BluetoothSocket reference](https://developer.android.com/reference/android/bluetooth/BluetoothSocket)
