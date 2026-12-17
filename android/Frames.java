package org.example.rc4wd;

final class Frames {
    private static final String HEX = "0123456789ABCDEF";

    static String encode(String payload) {
        int crc = 0;
        for (int i = 0; i < payload.length(); i++) {
            crc ^= payload.charAt(i);
            for (int k = 0; k < 8; k++) {
                crc = ((crc << 1) ^ ((crc & 128) != 0 ? 7 : 0)) & 255;
            }
        }
        return payload + "*" + HEX.charAt(crc >> 4) + HEX.charAt(crc & 15) + "\n";
    }

    static String drive(int throttle, int steering) {
        return encode("D," + throttle + "," + steering);
    }
}
