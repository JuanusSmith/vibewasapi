// position_tracker.h - Turns the sound card's clock into a position in the song.
//
// The device clock counts every frame played, including silence we insert when
// the decoder falls behind. To show the correct song time we need to subtract
// silence that played before real audio.
//
// Silence is held as "pending" until more real audio follows it. Trailing silence
// at the end of a track therefore never counts against the song position.
//
// Buffers are recorded when they are *sent*, a little before they play. So each recent
// stretch of silence is remembered with its place on the device clock, and only the
// part that has already played is subtracted. Subtracting it all at once would make
// the song time jump backwards whenever the decoder falls behind.
//
// This class is not thread-safe; only the render thread uses it.
#pragma once

class PositionTracker {
public:
    // Starts counting from `songFrames`. This is used after a seek (with 0) and
    // after reopening a device, because a new device's clock starts again at zero.
    void restartAt(long long songFrames) {
        frameOffset_ = songFrames;
        committedSilence_ = 0;
        pendingSilence_ = 0;
        submittedAudio_ = 0;
        gapCount_ = 0;
    }

    // Records one buffer sent to the device: `audioFrames` of music followed by
    // `silenceFrames` of padding.
    void onBufferFilled(long long audioFrames, long long silenceFrames) {
        if (audioFrames > 0) {
            if (pendingSilence_ > 0) {
                // This silence sits after everything sent before it. Only the newest
                // gaps are kept; older ones finished playing long ago.
                Gap& gap = gaps_[gapCount_ % kMaxGaps];
                gap.start = committedSilence_ + submittedAudio_;
                gap.length = pendingSilence_;
                ++gapCount_;
            }
            committedSilence_ += pendingSilence_;
            pendingSilence_ = 0;
            submittedAudio_ += audioFrames;
        }
        pendingSilence_ += silenceFrames;
    }

    // Converts the device clock's position into frames of the song actually heard.
    long long playedFrames(long long deviceFrames) const {
        long long silencePlayed = committedSilence_;
        const unsigned kept = gapCount_ < kMaxGaps ? gapCount_ : kMaxGaps;
        for (unsigned i = 0; i < kept; ++i) {
            const long long left = gaps_[i].start + gaps_[i].length - deviceFrames;
            if (left > 0) silencePlayed -= left < gaps_[i].length ? left : gaps_[i].length;
        }

        long long played = deviceFrames - silencePlayed;
        if (played < 0) played = 0;
        if (played > submittedAudio_) played = submittedAudio_;
        return frameOffset_ + played;
    }

    // Song position of the end of the audio handed to the device so far.
    long long submittedFrames() const { return frameOffset_ + submittedAudio_; }

private:
    // A stretch of silence with real audio after it, in device clock frames.
    struct Gap {
        long long start;
        long long length;
    };
    static constexpr unsigned kMaxGaps = 64;  // Far more than fit in a device buffer at once

    long long frameOffset_ = 0;       // Song position when this device clock started
    long long committedSilence_ = 0;  // Silence sent before real audio
    long long pendingSilence_ = 0;    // Silence not yet followed by real audio
    long long submittedAudio_ = 0;    // Real audio frames sent to this device
    Gap gaps_[kMaxGaps] = {};         // The newest gaps, reused in turn
    unsigned gapCount_ = 0;           // Gaps recorded since the last restart
};
