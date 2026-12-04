---
name: asset-audio-pipeline
description: >-
  Use this skill when adding, loading, or optimizing textures, sprite-sheet animations, fonts, sound effects
  (sf::Sound voice pools), or streaming music (sf::Music) in BEngine, or when verifying fallback assets and
  SFML resource lifetime safety.
---

# BEngine Asset & Polyphonic Audio Pipeline

## 1. Fallback Asset Invariants
Verify these four baseline files exist under `resources/` and are always loaded with strictly **lowercase** keys:
- `resources/textures/missing.png` -> tag `"missing"`
- `resources/textures/icon.png` -> window icon
- `resources/fonts/arial.ttf` -> tag `"arial"`
- `resources/audios/missing.wav` -> tag `"missing"`

Never call `_textures.at("Missing")` with uppercase `M` (known v1.0 crash in `src/AssetManager.cpp:84`).

## 2. Textures & Sprite-Sheet Animations
1. **Address Stability:** Store `sf::Texture`, `sf::Font`, and `sf::SoundBuffer` in node-based associative containers (`std::map` / `std::unordered_map`) so references remain valid while `sf::Sprite` / `sf::Text` / `sf::Sound` point to them.
2. **Sprite-Sheet Clips (v2.0 Standard):** Instead of loading `0.png..N.png` into separate `sf::Texture` objects:
   - Load one atlas `sf::Texture` per character/effect.
   - Define an `AnimationClip` holding `{ textureTag, std::vector<sf::IntRect> frames, float frameDuration, bool loop }`.
   - Advance frames via `AnimationSystem` using `frameDt` and update `sprite.setTextureRect(frames[currentFrame])`.
3. **Graceful Missing-Asset Handling:** Log a `Warn` via `Logger` when a load fails and return the `"missing"` / `"arial"` fallback reference without throwing.

## 3. Polyphonic Audio (`AudioManager`)
1. **Short SFX (`sf::SoundBuffer` + `sf::Sound` Pool):**
   - Maintain a fixed pool of `sf::Sound` voices (e.g., 16–32 slots).
   - When `PlaySfx(tag, volume, pitch)` is called, find the first voice with `getStatus() == sf::Sound::Stopped` (or recycle the oldest voice), bind the `sf::SoundBuffer` from `AssetManager`, apply `masterVolume * sfxVolume`, and call `play()`.
2. **Background Music (`sf::Music`):**
   - Stream `.ogg` / `.wav` music tracks via `sf::Music::openFromFile(...)` rather than decoding entire songs into `sf::SoundBuffer` RAM.
   - Expose `PlayMusic`, `PauseMusic`, `StopMusic`, and `SetMusicVolume`.

## Validation Steps
- Requesting an unknown texture/animation/font/audio tag returns the fallback cleanly without throwing `std::out_of_range`.
- Playing 3+ overlapping sound effects simultaneously does not cut off earlier sounds.
- `AssetManager::CheckContent` returns `true` or `false` on every code path (textures, fonts, audios, animations).
