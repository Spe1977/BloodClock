// One output stream for the single clock window. All three calls originate
// on the UI thread. SDL owns its decoded copy, never a borrowed Blood slice.
#include <SDL3/SDL.h>
#include <limits.h>

static SDL_AudioStream *stream;
static Uint8 *samples;
static Uint32 length;
static Uint32 rng = 0x6d2b79f5u;

static float next_unit(void) {
    rng ^= rng << 13;
    rng ^= rng >> 17;
    rng ^= rng << 5;
    return (float)(rng & 0x00ffffffu) / 16777216.0f;
}

static void release_audio(void) {
    if (stream) SDL_DestroyAudioStream(stream);
    SDL_free(samples);
    stream = NULL;
    samples = NULL;
    length = 0;
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
}

void bloodclock_audio_close(void) {
    if (stream) release_audio();
}

bool bloodclock_audio_open(const Uint8 *wav, size_t size) {
    if (stream) return true;
    if (!wav || !size || !SDL_InitSubSystem(SDL_INIT_AUDIO)) return false;
    SDL_AudioSpec spec;
    SDL_IOStream *src = SDL_IOFromConstMem(wav, size);
    if (src && SDL_LoadWAV_IO(src, true, &spec, &samples, &length)
            && length && length <= INT_MAX) {
        stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
        if (stream && SDL_ResumeAudioStreamDevice(stream)) return true;
    }
    release_audio();
    return false;
}

void bloodclock_audio_play(void) {
    if (stream && SDL_GetAudioStreamQueued(stream) == 0) {
        SDL_SetAudioStreamFrequencyRatio(stream, 0.86f + next_unit() * 0.20f);
        SDL_SetAudioStreamGain(stream, 0.76f + next_unit() * 0.24f);
        SDL_PutAudioStreamData(stream, samples, (int)length);
        SDL_FlushAudioStream(stream);
    }
}
