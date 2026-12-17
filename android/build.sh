#!/usr/bin/env bash
# Build a locally signed test APK using the Android SDK and JDK 17.
set -euo pipefail
cd "$(dirname "$0")"
sdk="${ANDROID_HOME:-${ANDROID_SDK_ROOT:-}}"
: "${sdk:?Set ANDROID_HOME to the Android SDK}"
bt="$(find "$sdk/build-tools" -mindepth 1 -maxdepth 1 -type d | sort -V | tail -1)"
api="$(find "$sdk/platforms" -name android.jar | sort -V | tail -1)"
test -f "$api" && test -x "$bt/aapt2"
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
mkdir -p "$work/classes" "$work/dex" build
javac -encoding UTF-8 -source 8 -target 8 -bootclasspath "$api" -d "$work/classes" Frames.java Remote.java
jar cf "$work/app.jar" -C "$work/classes" .
"$bt/d8" --lib "$api" --min-api 26 --output "$work/dex" "$work/app.jar"
"$bt/aapt2" link -I "$api" --manifest AndroidManifest.xml -o "$work/app.apk"
(cd "$work/dex" && zip -q "$work/app.apk" classes.dex)
"$bt/zipalign" -f 4 "$work/app.apk" "$work/aligned.apk"
# Disposable debug identity. No release credentials are stored in the repo.
keytool -genkeypair -keystore "$work/debug.jks" -alias test -keyalg RSA -keysize 2048 \
  -validity 365 -storepass android -keypass android -dname "CN=RC bench build" >/dev/null
"$bt/apksigner" sign --ks "$work/debug.jks" --ks-key-alias test --ks-pass pass:android \
  --key-pass pass:android --out build/RC4WD-debug.apk "$work/aligned.apk"
"$bt/apksigner" verify --verbose build/RC4WD-debug.apk
