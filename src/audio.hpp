#ifndef CHIP8_SRC_AUDIO_HPP
#define CHIP8_SRC_AUDIO_HPP

#include <SDL2/SDL.h>
#include <atomic>

/// Generates a square-wave beep via SDL2's audio callback interface.
///
/// Call init() once at startup, then setPlaying(true/false) each frame based
/// on the CHIP-8 sound timer. The callback runs on a background thread, so
/// playing_ is an atomic.
class Audio {
public:
  Audio();
  ~Audio();

  /// Opens the SDL audio device and starts the audio thread.
  /// Returns false (and logs) if the device cannot be opened.
  bool init();

  /// Enables or disables the beep tone without closing the device.
  void setPlaying(bool playing);

private:
  static void audioCallback(void *userdata, Uint8 *stream, int len);

  SDL_AudioDeviceID deviceId_{0};
  std::atomic<bool> playing_{false};
  int phase_{0}; ///< Position within the current square-wave period (callback-thread only).
};

#endif // CHIP8_SRC_AUDIO_HPP
