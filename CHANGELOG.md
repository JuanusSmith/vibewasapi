# Changelog

What changed in each version of Vibe Wasapi, newest first. The DLLs for every version are on the [Releases page](https://github.com/JuanusSmith/vibewasapi/releases).

## v0.9 (2026-12-23)

This is a bug-fix release.

**Settings**
- **Your chosen device is no longer forgotten:** if the selected device was switched off (Bluetooth headphones, for example), opening the settings window and clicking OK replaced it with the system default. It now stays in the list, marked "(not connected)", and stays selected.
- **Device names with "&"** are shown correctly in the Now playing box.

**Playback**
- **Pausing between tracks works:** a pause pressed while one track was handing over to another in a different format was ignored, and the next track played anyway. The next track now starts paused.
- **Track endings:** when the next track has a different format, the plug-in could briefly think the old track had finished while its last audio was still on the way to the device, which could cut the ending slightly short.
- **Mono and surround stay bit-perfect with pan off-centre:** pan has no effect on these tracks, but it still switched on software volume and dither.
- **Seeking in exclusive mode:** the plug-in sent the device two buffers in a row after a seek. A strict driver could have rejected the second one, causing a gap of about a second.
- **Very low sample rates:** with a short buffer setting, some input plug-ins could wait forever for enough free space, so playback never started. The buffer now always holds at least 4,096 frames. At 44.1 kHz and above, your buffer setting is used exactly as before.

**Song time**
- **After a device disconnects,** the time display no longer falls behind the music.
- **After a brief dropout,** the time display no longer jumps backwards.

**For developers:** new unit and smoke tests for these fixes, and a changelog covering every version.

**All code changes:** https://github.com/JuanusSmith/vibewasapi/compare/v0.8...v0.9

## v0.8 (2026-11-21)

- **Accurate time display while seeking:** right after a seek, the time display and seek bar briefly jumped ahead, by as much as the time played since the previous seek (for example 1:44 instead of 1:30), for about a tenth of a second before snapping back. They now show the seek target straight away and count up from there. This affected v0.6 and v0.7.
- **No more delay when pausing or seeking with nothing queued:** if a pause or seek happened when no audio was waiting to play (for example when scrubbing quickly along the seek bar, near the end of a track, or on a slow stream), the plug-in waited about a quarter of a second for a fade-out that had nothing left to fade. It now goes ahead at once.
- **For developers:** unit tests for both fixes, and comments explaining them in the code.

**All code changes:** https://github.com/JuanusSmith/vibewasapi/compare/v0.7...v0.8

## v0.7 (2026-11-20)

- **Now playing status:** the settings window shows the device, exclusive or shared mode, format and latency, and whether playback is bit-perfect, dithered, or using software volume. It updates live, including when you pause or move the volume slider.
- **Why exclusive mode wasn't used:** when exclusive mode falls back to shared mode, the window explains why in plain words, for example that the device doesn't accept 44.1 kHz audio in exclusive mode. Devices that fail to open are explained the same way.
- **Exclusive-mode format list:** the window lists which formats the selected device accepts in exclusive mode, from 44.1 to 192 kHz, and refreshes when you choose another device.
- **Dither:** when audio has to lose detail (a source deeper than the device accepts, software volume or pan, or the short fades), TPDF dither keeps quiet passages and fade-outs clean. Bit-perfect playback, 32-bit and float output are never changed.
- **For developers:** the song-time logic for seeks and gapless track changes is now a separate, unit-tested class, and the code has had a clean-up pass.

**All code changes:** https://github.com/JuanusSmith/vibewasapi/compare/v0.6...v0.7

## v0.6 (2026-11-20)

- **Gapless playback:** when the next track has the same sample rate, channels and bit depth, it continues on the same open stream with no gap or click. Tracks in a different format still play their ending in full before the device reopens.
- **Click-free pause, seek and stop:** the sound fades out over 15 ms before stopping and fades back in on resume. Normal playback is untouched, so it stays bit-perfect.
- **Exclusive-mode crash fixed:** Windows could unload one of its own audio components (`audiokse.dll`) while that component's background thread was still running, crashing the player during fast track changes or seeks in exclusive mode. This affected earlier versions too. The plug-in now keeps the component loaded until the player exits.
- **Position after unpausing in exclusive mode:** the time display now keeps counting after you unpause.
- **Smoke test:** new gapless, format-change and last-track tests, and an optional sample rate for testing exclusive mode on devices that accept only certain rates.

**All code changes:** https://github.com/JuanusSmith/vibewasapi/compare/v0.5...v0.6

## v0.5 (2026-11-18)

- **Automatic device recovery:** if your output device disconnects, playback now waits for it and continues from the same position when it returns. The previous 5-second limit is gone.
- **Follows the Windows default device:** when the plug-in is set to **System default device**, playback moves with Windows as the default output changes, including back to your headphones when they reconnect.
- **More reliable track changes:** Winamp can safely call the plug-in from several threads at once while tracks open and close.
- **Pause and seek can't get lost:** requests made while a device is reconnecting are now carried out once it is ready.
- **Steadier real-time audio:** the audio thread no longer waits on the decoder, which reduces the risk of dropouts at low latency settings.
- **Cleaner project:** the code is now split into commented modules, with automated tests and a GitHub build for both 32-bit and 64-bit.

**Behavior change:** if a device never returns, the track stays paused at that position until you press Stop or choose another output.

**All code changes:** https://github.com/JuanusSmith/vibewasapi/compare/v0.4...v0.5

## v0.4 (2026-11-18)

- **Fixed resume after a disconnect while paused:** if you pause a track, disconnect your device (for example, by turning off Bluetooth headphones), and reconnect it, unpausing now resumes playback. You no longer need to press Stop and then Play.
- **Long disconnects while paused:** the plug-in now waits until you unpause before reopening the device, so it no longer uses up its reconnect attempts during the pause.
- **Song position is kept:** the track position no longer resets when the device disappears during a pause.

**Note:** reconnect the device before you unpause. If it is still unavailable, the plug-in retries for about 5 seconds and then gives up until the track is stopped and started again.

**All code changes:** https://github.com/JuanusSmith/vibewasapi/compare/v0.3...v0.4

## v0.3 (2026-11-17)

- **Version info added:** the DLL now includes its product name, version, author and copyright, which also appear in its Windows file properties.
- **Shorter name in Preferences:** the plug-in now appears as `Vibe Wasapi v0.3`. The file name is gone from the title, so it no longer wraps onto the description line in WACUP's output list.
- **New build toolchain:** the prebuilt DLLs are now compiled with Visual Studio instead of MinGW-w64, and they are smaller as a result.

There are no changes to audio playback code in this release.

**All code changes:** https://github.com/JuanusSmith/vibewasapi/compare/v0.2...v0.3

## v0.2 (2026-11-17)

- **More reliable start:** opening the device is retried when it is briefly unavailable, which fixes error 0x88890004 when adding a track and playing it straight away.

**All code changes:** https://github.com/JuanusSmith/vibewasapi/compare/v0.1...v0.2

## v0.1 (2026-11-15)

- First release: exclusive and shared-mode WASAPI output for Winamp and WACUP.
