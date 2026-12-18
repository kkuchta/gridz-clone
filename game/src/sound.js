// Sound output, modelled on Gridz 1.5.1's SoundSystem and PGSoundSystem (re/decomp/by_class/).
// It only plays what the simulation and front end report; nothing here feeds back into the game.
//
// What the original does, from the PowerPC code:
// - StartSoundSystem opens 12 Sound Manager channels. BeginSound @ 0x100127a0 looks the id up in
//   the current sound set and, if it is there, takes the channel at the head of the channel list
//   (Get(0), Remove(0)), quiets it, SndPlays the sound on it asynchronously, and appends the
//   channel again. So the 13th overlapping sound cuts off the oldest one, and an id outside the
//   set plays nothing.
// - InitSoundSet loads an Slst resource as the current set after StopSoundEffects, which quiets
//   every channel. The title loads Slst 1001 and the game Slst 1000 (StartGame @ 0x1002c000).
// - No music plays. An Slst that starts with −2 gets a random Background Sound (29001–29006,
//   GetRandom(6)), but StartLoopedSoundEffect @ 0x100118d0 only adjusts the id and returns, and
//   the song calls (SetSongVolume, EndSong, IsSongDone, ...) are empty. The only SndPlay in the
//   application is BeginSound's.
// - Volume does nothing: SetEffectVolume stores the level, but ChangeSoundVolume @ 0x10012660,
//   the only place that would apply it, is a bare blr. Every sound plays at full level.
// - The sound and music-mode prefs only set check marks on menu 132, which 1.5.1 does not ship.
import { ROOT, enc, limited } from './assets.js';

export const SET = { MAIN: 1000, TITLE: 1001, ROBOT_CHOICES: 1003 };
export const SOUND = { ROAR: 30000 };
const SET_FILES = { [SET.MAIN]: '1000 Main Sound IDs.json', [SET.TITLE]: '1001 Title Screen Sound IDs.json',
  [SET.ROBOT_CHOICES]: '1003 Robot Choices Sound IDs.json' };
const CHANNELS = 12;

// Reads the Slst sound sets. The −2 background marker and the −1 end mark are not sounds.
export async function loadSoundSets() {
  const sets = {};
  for (const [id, file] of Object.entries(SET_FILES)) {
    const r = await fetch(enc(`${ROOT}/Sound/Slst/${file}`));
    sets[id] = (await r.json()).decoded.ids.filter(n => n > 0);
  }
  return sets;
}

export class Sound {
  /** @param {Record<string, string>} manifest  snd id → WAV file, from sounds.json
   *  @param {Record<string, number[]>} sets  Slst id → snd ids
   *  @param {BaseAudioContext} [ctx] */
  constructor(manifest, sets, ctx = new AudioContext()) {
    this.manifest = manifest;
    this.sets = sets;
    this.ctx = ctx;
    this.enabled = true;
    this.registered = new Set();
    this.buffers = new Map();
    // The channel list, oldest first. Each entry holds the source playing on it, if any.
    this.channels = Array.from({ length: CHANNELS }, () => ({ src: null }));
    // SoundSystem::SetEffectVolume: the options screen's effect level 0-8 plays at level · 32 / 256.
    this.out = ctx.createGain();
    this.out.connect(ctx.destination);
  }
  setLevel(level) { this.out.gain.value = (level * 32) / 256; }

  // Browsers start an AudioContext suspended until the page gets a click or key press.
  unlock() { if (this.ctx.state === 'suspended') /** @type {AudioContext} */ (this.ctx).resume(); }

  // InitSoundSet: quiet every channel and register the set's sounds.
  useSet(id) {
    for (const ch of this.channels) this.quiet(ch);
    this.registered = new Set(this.sets[id] ?? []);
    for (const s of this.registered) this.buffer(s);
  }

  // StartSoundEffect. A sound reported before its WAV has decoded starts once it has, unless a
  // later sound has taken its channel by then.
  play(id) {
    if (!this.enabled || !this.registered.has(id) || this.ctx.state !== 'running') return;
    const ch = this.channels.shift();
    this.channels.push(ch);
    this.quiet(ch);
    const token = {};
    ch.src = token;
    this.buffer(id).then(buf => {
      if (ch.src !== token) return;
      const src = this.ctx.createBufferSource();
      src.buffer = buf.audio;
      src.playbackRate.value = buf.rate;
      src.connect(this.out);
      src.start();
      ch.src = src;
    });
  }

  quiet(ch) {
    if (ch.src?.stop) ch.src.stop();
    ch.src = null;
  }

  // The WAV headers round rates such as 22254.545 Hz to whole numbers; the snd's .json beside it
  // has the exact Fixed rate, which sets the playback rate.
  buffer(id) {
    if (!this.buffers.has(id)) {
      const path = `${ROOT}/Sound/snd/${this.manifest[id]}`;
      this.buffers.set(id, Promise.all([
        limited(() => fetch(enc(path)).then(r => r.arrayBuffer())).then(b => this.ctx.decodeAudioData(b)),
        limited(() => fetch(enc(path.replace(/\.wav$/, '.json'))).then(r => r.json())),
      ]).then(([audio, info]) => ({ audio, rate: info.sampleRateHz / info.wavSampleRate })));
    }
    return this.buffers.get(id);
  }
}
