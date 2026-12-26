# dxd-parsec

Personal iPhone and iPad development fork of [NearFrame/OpenParsec](https://github.com/NearFrame/OpenParsec). The app uses SwiftUI and a third-party Parsec SDK. This project is unaffiliated with Parsec.

## Local device testing

1. Confirm your SDK access under the [mirrored SDK terms](https://github.com/MalfoyJW/parsec-sdk/blob/master/LICENSE.md), including the developer account requirement in section 3.
2. Run `git submodule update --init --recursive` and open `OpenParsec.xcodeproj` with Xcode 27.3.
3. Choose your development team under Signing & Capabilities and a unique bundle identifier if needed. The deployment target is iOS 15.
4. Select your connected device and press Run. Check audio startup, mute and resume, background reconnect and controller input.

This fork publishes source only. The SDK is a pinned submodule. Its license is separate from the GPL covering the app. Section 5 limits redistribution to components expressly identified for distribution. We have not confirmed that permission for this iOS framework. [Apple guideline 2.2](https://developer.apple.com/app-store/review/guidelines/#beta-testing) also expects TestFlight apps to be intended for public distribution.

## Audio regression test

Run on macOS with Xcode installed. This exercises allocation failures, playback startup, silence accounting, reset and oversized input using a mock queue.

```sh
mkdir -p build
clang Tests/audio.c -framework AudioToolbox -o build/audio-test && build/audio-test
```

## Touch Control
Touch modes can be set in Settings or the stream menu. Touchpad moves the cursor like a laptop trackpad, Direct clicks where the finger lands.

| Gesture | Action |
| --- | --- |
| Tap | Click |
| 2-finger tap | Right click |
| Press and hold | Drag (Touchpad) |
| 2-finger drag | Scroll |
| Pinch | Zoom, with Pinch to Zoom on |
| 3-finger tap | On-screen keyboard |
| Swipe in from the left edge | Stream menu, when the buttons are hidden |

## Mouse & Keyboard
Hardware mice and keyboards are supported.

Option Key as Command can be turned on in Settings for Mac hosts.

Windows Korean Keyboard can be turned on in Settings for Windows hosts using Korean Microsoft IME (101-key Type 1); it repurposes Right Alt as 한/영.

Caps Lock as Esc / Fn (experimental) can be turned on in Settings for keyboards without an easy Esc key: tap Caps Lock for Esc, hold it with 1–9, 0, − or = for F1–F12.

## Game Controllers
One controller is supported. Pressing any trigger during a stream registers it with Parsec. The host needs the virtual USB driver installed.

## Video
Metal is the default renderer, OpenGL can be picked in Settings.

The stream pauses in the background, resumes on return and reconnects after a network drop.

## Troubleshooting
Error codes are explained on Parsec's [error codes page](https://support.parsec.app/hc/en-us/articles/32381281333012-All-Error-Codes).

For "Couldn't reach the host" (-6023) inside LiveContainer, turn on Local Network for LiveContainer in the Settings app.

Microphone passthrough isn't supported by the last public release of the Parsec SDK.

## Lag / Low Bitrate Issue
For sudden lag or a bitrate that hardly goes over 10 Mbps, run Steam Link's network test. Constant spikes in the graph mean a problem with Apple that the app can do little about, see [here](https://github.com/moonlight-stream/moonlight-ios/issues/627) for more discussion.

## Contributing
See [CONTRIBUTING](CONTRIBUTING.md).

## License
[GPL-3.0](LICENSE)
