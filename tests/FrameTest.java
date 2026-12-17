package org.example.rc4wd;
public final class FrameTest {
    public static void main(String[] args) {
        System.out.print(Frames.encode("ARM"));
        for (int t = -100; t <= 100; t++)
            for (int s = -100; s <= 100; s++)
                System.out.print(Frames.drive(t, s));
        System.out.print(Frames.encode("STOP"));
    }
}
