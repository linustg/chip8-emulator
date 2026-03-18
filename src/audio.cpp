#include "audio.hpp"

#include <SDL2/SDL.h>

static constexpr int SAMPLE_RATE = 44100;
static constexpr int TONE_HZ    = 440;
static constexpr int AMPLITUDE  = 3000; ///< Volume (0–32767).

void Audio::audioCallback(void *userdata, Uint8 *stream, int len) {
  Audio  *audio   = static_cast<Audio *>(userdata);
  Sint16 *buf     = reinterpret_cast<Sint16 *>(stream);
  int     samples = len / sizeof(Sint16);

  if (!audio->playing_) {
    SDL_memset(stream, 0, len);
    audio->phase_ = 0;
    return;
  }

  static constexpr int PERIOD = SAMPLE_RATE / TONE_HZ;
  static constexpr int HALF   = PERIOD / 2;

  for (int i = 0; i < samples; ++i) {
    buf[i]       = (audio->phase_ < HALF) ? AMPLITUDE : -AMPLITUDE;
    audio->phase_ = (audio->phase_ + 1) % PERIOD;
  }
}

Audio::Audio() = default;

Audio::~Audio() {
  if (deviceId_)
    SDL_CloseAudioDevice(deviceId_);
}

bool Audio::init() {
  SDL_AudioSpec desired{};
  desired.freq     = SAMPLE_RATE;
  desired.format   = AUDIO_S16SYS;
  desired.channels = 1;
  desired.samples  = 512;
  desired.callback = audioCallback;
  desired.userdata = this;

  deviceId_ = SDL_OpenAudioDevice(nullptr, 0, &desired, nullptr, 0);
  if (!deviceId_) {
    SDL_Log("Failed to open audio device: %s", SDL_GetError());
    return false;
  }

  SDL_PauseAudioDevice(deviceId_, 0); // un-pause; callback will output silence until play() is called
  return true;
}

void Audio::setPlaying(bool playing) { playing_ = playing; }
