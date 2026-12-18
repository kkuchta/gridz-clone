// Browser front end. The simulation runs once per animation frame with `now` = 60 Hz ticks since
// load, like TickCount(); a frame may advance 0, 1, 2 or more ticks. Every input the simulation
// reads goes through the Recorder, so a session can be saved and replayed tick for tick.
import { parseLevels, LEVELS_PATH } from './engine/levels.js';
import { Game, KEY } from './engine/game.js';
import { DEFAULT_CONTROLS, CTL } from './engine/ui.js';
import { MAC_KEY } from './keycodes.js';
import { ControlsDialog, loadControlsDialogArt } from './controls-dialog.js';
import { MacCursor } from './cursor.js';
import { inView, paletteButtonAt } from './engine/ui.js';
import { Recorder, runReplay } from './engine/replay.js';
import { Rng } from './engine/rng.js';
import { GAME } from './engine/constants.js';
import { loadArt, loadCustomArt, loadSavedArt, loadHelpArt, loadLoadingPicture, loadMenuArt, loadOptionsArt, loadOptionsScreenArt, loadSetupArt, loadTitleArt, robotLists, setPlayerLooks } from './assets.js';
import { MainMenu, SetupScreen, OptionsScreen, HelpScreen, CustomLevelScreen, SavedGameScreen, NameDialog, helpLine } from './menus.js';
import { listSaves, createSave, writeSave } from './saves.js';
import { FrontIds, FRONT_IDS } from './front-ids.js';
import { MenuBar, loadMenuBarArt, drawPaused, MENU_BAR_CANVAS, AboutDialog, loadAboutArt } from './menubar.js';
import { Sound, loadSoundSets, SET, SOUND } from './sound.js';
import { renderView, renderConsole, renderCustom, renderSaved, renderNameDialog, customBoard, renderHelp, renderLoading, renderMenu, renderOptions, renderOptionsScreen, optionsMonitor, renderSetup, renderTitle, summaryButtons, TitleSequence, setScreenMode, renderMenuBarConsole, W, H, viewRows } from './render.js';

const $ = s => document.querySelector(s);
const MENU_BAR = 20;
/** @type {HTMLCanvasElement} */
const canvas = $('#board'), ctx = canvas.getContext('2d');
canvas.width = W; canvas.height = H;
/** @type {HTMLCanvasElement} */
const barCanvas = $('#menubar');
barCanvas.width = MENU_BAR_CANVAS.w; barCanvas.height = MENU_BAR_CANVAS.h;
const params = new URLSearchParams(location.search);
// The Restart, Next level and replay controls are ours, not the original's: ?debug shows them, as
// do the capture views that report through them.
if (params.has('debug') || params.has('replay') || params.has('sweep')) $('#debug').hidden = false;
// The game window is a fixed 640 x 460 under the original's 640 x 480 screen's 20-row menu bar.
// Show the screen at the largest whole number of device pixels per game pixel that fits beside
// the page's controls, or shrunk evenly when even 1 does not fit, so it never stretches out of
// shape. The menu bar's canvas lies over the top, tall enough for the File menu to drop.
function fitCanvas() {
  const screen = $('#screen'), dpr = devicePixelRatio || 1;
  const rest = document.body.getBoundingClientRect().height - screen.getBoundingClientRect().height;
  const fit = Math.min((innerWidth - 24) / W, (innerHeight - rest) / (H + MENU_BAR)) * dpr;
  const k = (fit >= 1 ? Math.floor(fit) : Math.max(fit, 0.25)) / dpr;
  canvas.style.width = `${W * k}px`;
  canvas.style.height = `${H * k}px`;
  screen.style.paddingTop = `${MENU_BAR * k}px`;
  barCanvas.style.width = `${barCanvas.width * k}px`;
  barCanvas.style.height = `${MENU_BAR_CANVAS.h * k}px`;
  macCursor.setScale(k);
}
const macCursor = new MacCursor($('#screen'));
// The window point under the mouse, for the Mac cursor (null off the game window), and whether
// the last frame showed the loading picture.
/** @type {[number, number] | null} */
let pointer = null;
let loadingShown = false;
addEventListener('resize', fitCanvas);
fitCanvas();
// A game draws at its screen mode's size (render.js setScreenMode); the menus and title at 640 x 460.
function useScreenMode(m, screen) {
  setScreenMode(m, screen);
  if (canvas.width === W && canvas.height === H) return;
  canvas.width = W; canvas.height = H; barCanvas.width = W;
  fitCanvas();
}

// The Toolbots loading picture shows while the art loads, then the title screen plays unless
// the URL picks a level. A click or a key skips the title.
const loadingPicture = await loadLoadingPicture();
showLoading();
const levels = parseLevels(new Uint8Array(await (await fetch('../' + encodeURI(LEVELS_PATH))).arrayBuffer()));
const showTitle = !params.has('level') && !params.has('replay');
// The game art loads behind the title, which needs only its own art; a level waits for both.
const artLoad = loadArt();
// A level picked in the URL loads the title's and the menus' art behind it too, for Quit.
const titleLoad = loadTitleArt();
const [manifest, soundSets] = await Promise.all([fetch('src/sounds.json').then(r => r.json()), loadSoundSets()]);
let title = showTitle ? await titleLoad : null;
if (!title) titleLoad.then(t => { title = t; });
let art = showTitle ? null : await artLoad;
// The title's text lines use the game's bitmap font once it is in.
if (!art) artLoad.then(a => { art = a; });
// The options screen's settings, kept like the original's preferences file: effect level 4 and
// 640 x 480 (screen mode 4) until changed.
const fxLevel = () => Number(localStorage.getItem('gridz.fxLevel') ?? 4);
const screenMode = () => Number(localStorage.getItem('gridz.screenMode') ?? 4);
const sound = new Sound(manifest, soundSets);
sound.setLevel(fxLevel());
// The title runs on the same 60 Hz tick clock as the game: each animation frame advances it by
// the ticks since the last one.
let titleSeq = showTitle ? new TitleSequence() : null, titleT0 = performance.now(), titleLast = 0;
const firstLevel = Number(params.get('level') ?? 1) - 1;
// A title skipped before the game art is in shows the loading picture until it is. The main
// menu follows; New Game opens the player-setup screen, whose OK starts the first level.
const menuArtLoad = Promise.all([loadMenuArt(), loadSetupArt(), loadOptionsScreenArt(), loadHelpArt(), loadCustomArt(), loadSavedArt()]);
let menuArt = null, setupArt = null, prefsArt = null, helpArt = null, customArt = null, savedArt = null;
if (!showTitle) menuArtLoad.then(([m, s, o, h, c, l]) => { [menuArt, setupArt, prefsArt, helpArt] = [m, s, o, h]; customArt = { ...s, ...c }; savedArt = { ...s, ...l }; });
/** @type {MainMenu | null} */
let menu = null;
/** @type {SetupScreen | null} */
let setup = null;
/** @type {OptionsScreen | null} */
let prefs = null;
/** @type {HelpScreen | null} */
let help = null;
/** @type {CustomLevelScreen | null} */
let custom = null;
/** @type {SavedGameScreen | null} */
let saved = null;
/** @type {NameDialog | null} */
let nameDialog = null;
// ChangePlayerName: OK with some text renames the player; Cancel or an empty answer keeps the name.
function closeNameDialog(b) {
  if (b === 'ok' && nameDialog.text && setup) { setup.name = nameDialog.text; localStorage.setItem('gridz.name', setup.name); frontIds?.nameText(setup.name); }
  nameDialog = null;
}
// The campaign's save file (PowerGridGame +0xbc6): made by New Game, picked on Saved Game, none
// for a custom game. `savedWin` is the level whose win it has recorded.
/** @type {import('./saves.js').Save | null} */
let campaign = null;
const savedWins = new WeakSet();
// What the Custom Level screen starts from: the last game's board size (+0x31c, 8 before any
// game) and the token bank's item 0, which the summary and the screen itself change.
let lastBoardSize = 8, lastBank = null;
// Option, which makes the token buttons and arrows step by 10.
let optionKey = false;
let menuT0 = 0, menuLast = 0;
async function endTitle() {
  titleSeq = null; showLoading();
  art = await artLoad; let c, l; [menuArt, setupArt, prefsArt, helpArt, c, l] = await menuArtLoad;
  customArt = { ...setupArt, ...c }; savedArt = { ...setupArt, ...l };
  frontIds ??= new FrontIds();
  toMenu();
}
// The object id counter the front end has reached (front-ids.js); null when the page skipped
// the title (?level), where a game starts at 363 as after ⌘O, New Game and OK.
/** @type {FrontIds | null} */
let frontIds = null, menusShown = 0;
// The art the session's games have made, which a later New Game doesn't make again (game.js
// populate). Only tracked with the front end's id counter.
/** @type {{ players: number, tokens: boolean, buttons: number[], winSummary: boolean } | null} */
let sessionArt = null;
function keepSessionArt(g) {
  if (g.artMade) sessionArt = { ...g.artMade, buttons: [...g.artMade.buttons] };
}
function toMenu() {
  if (game) lastBank = game.tokenBank[0] ?? 0;
  if (game && frontIds) { frontIds.leaveGame(game); keepSessionArt(game); }
  frontIds?.screen(menusShown++ ? FRONT_IDS.menu : FRONT_IDS.launch, menuArt.helpLine);
  paused = false; // ClearGame
  useScreenMode(4);
  game = null; setup = null; prefs = null; help = null; custom = null; saved = null; menu = new MainMenu(); menuT0 = performance.now(); menuLast = 0; }
// The Presents screen before the title loads the title sound set and roars (PowerGridGame::DoMethod
// 0x19d). A browser lets it sound only if the page may already play audio.
if (titleSeq) { sound.useSet(SET.TITLE); sound.play(SOUND.ROAR); }

/** @type {{ selected: number | null, down?: boolean, custom?: boolean, texts?: { level?: string, tokens?: string, values?: string[] }, beforeBall?: (ctx: CanvasRenderingContext2D) => void }} */
const ui = { selected: null, down: false, custom: false };
let game, recorder, t0, paused = false, replaying = null;
// A capture tick's picture is composed from several passes, so the loop must not redraw it.
let still = false;
// The mouse in Mac screen pixels: the canvas is the 640 x 460 game window under the 20-pixel
// menu bar. `click` is a mouseDown since the last pass and `down` whether the button is held.
let mouse = [-1, -1], click = null, down = false;
// A summary button pressed since the last pass: the engine leaves the level before the next pass.
let nextLevel = false;
const held = new Set();
// The control table: the prefs file's copy (GDCPrefs +0x232, kept in localStorage) and the live
// one the game reads (0x100b7798), loaded from the prefs at launch (GetControls).
function savedControls() {
  try { const c = JSON.parse(localStorage.getItem('gridz.controls') ?? 'null'); if (Array.isArray(c) && c.length === DEFAULT_CONTROLS.length) return c; } catch { /* bad prefs */ }
  return [...DEFAULT_CONTROLS];
}
let controls = savedControls();
/** @type {number[] | null} a change for the next pass's input */
let pendingControls = null;
// Keys down at any moment since the last pass read them (MyKeyMap, which CopyKeys ORs into).
let seen = new Set();
// MPKeyTask's CopyKeys ORs GetKeys into MyKeyMap every 32 ms, so a pass sees the keys down at
// those polls since its last snapshot, and a tap that falls between two polls is never seen
// (play-1 matches only with its logged polls).
setInterval(() => { for (const k of held) seen.add(k); }, 32);
let capsLock = false;

function toTitle() { paused = false; useScreenMode(4); game = null; titleSeq = new TitleSequence(); titleT0 = performance.now(); titleLast = 0; }
/** @type {object | Promise<void> | null} */
let optionsArt = null;

// The setup screen's choices stay with the game across restarts and later levels.
let gameOptions = {};
const paramTokens = () => Math.max(0, Math.min(180, Math.trunc(Number(params.get('tokens') ?? 0)) || 0));
function start(level, options = gameOptions) {
  gameOptions = options;
  paused = false; // ClearGame
  ui.custom = false;
  // ?tokens=N is the player screen's starting token count (↑ and ↓ there, 0 to 180).
  const tokens = [paramTokens()];
  const header = { seed: 1, sound: sound.enabled, level, gameType: Number(params.get('type') ?? GAME.BASE), aiType: 2, tokens, screenMode: screenMode(), controls: controls.slice(),
    ...(frontIds ? { firstObjectId: frontIds.next, ...(sessionArt ? { art: sessionArt } : {}) } : {}), ...options };
  game = new Game({ levels, ...header });
  useScreenMode(header.screenMode);
  setPlayerLooks(art, options.look, options.texture);
  lastBoardSize = options.custom?.boardSize ?? levels[level].boardSize;
  recorder = new Recorder(header);
  sound.useSet(SET.MAIN); // StartGame
  t0 = performance.now();
  replaying = null;
  ui.selected = null;
  $('#message').textContent = '';
}

// The robot the engine's selector selected (SelectPiece: a robot you buy is selected).
function engineSelection() { return game.cursor?.controller.selected.find(t => t.alive)?.id ?? null; }

function ticks() { return 1 + Math.floor(((performance.now() - t0) * 60) / 1000); }

// The keys the game reads, as the Mac key codes GetCurrentKeyboardSnapShot reports: the control
// table's keys (palette 1-9 and 0, the scrolling keys) and Shift (docs/decompile/player.md).
// A pass takes the keys the polls saw since the previous pass's snapshot (KeyboardSnapShot), so a
// release shows one pass late.
function keys() {
  const want = new Set([...controls, KEY.SHIFT]);
  const k = [...seen].filter(c => want.has(c));
  seen = new Set();
  if (capsLock) k.push(KEY.CAPS);
  return k.sort((a, b) => a - b);
}

function menuKeys() { const k = seen; seen = new Set(); return k; }

// HandleMenu. Pause toggles on the game's real pause flag, and only it sets and clears the File
// menu's check mark, so the mark goes stale when Quit or a screen change (ClearGame) unpauses.
// Pausing saves real-time mode and turns it off, which greys the menus; resuming restores it.
// Quit unpauses and sends the game 0x353: a game goes back to the main menu, and on any other
// screen the browser's stand-in for quitting is the title. About shows its dialog. Use Default
// Controls writes the default control table to the prefs and loads it; Set Custom Controls loads
// the saved table and opens its dialog, whose OK saves the table and whose Cancel reloads the
// saved one (HandleOptionMenu). Serial Number (the game counts as registered) and the system's
// Help items do nothing.
let pauseMark = false, realTime = true, savedRealTime = true;
/** @type {ControlsDialog | null} */
let controlsDialog = null;
const controlsArt = loadControlsDialogArt();
function chooseControls(c) {
  controls = c;
  // The game reads the table every pass, so a running game's input stream records the change.
  if (game && !replaying) pendingControls = c.slice();
}
function closeControls(b) {
  if (b === 'ok') localStorage.setItem('gridz.controls', JSON.stringify(controlsDialog.table));
  chooseControls(b === 'ok' ? controlsDialog.table : savedControls());
  controlsDialog = null;
  refresh();
}
/** @type {AboutDialog | null} */
let about = null;
const aboutArt = loadAboutArt();
function togglePause() {
  if (!game) return;
  if (!paused) { pauseMark = true; paused = true; savedRealTime = realTime; realTime = false; }
  else { pauseMark = false; paused = false; realTime = savedRealTime; }
  still = false;
}
function quit() {
  paused = false; still = false; nameDialog = null;
  if (game && !replaying && menuArt) toMenu();
  else if (title && (game || menu || setup || prefs || help || custom || saved)) toTitle();
}
const menuBar = new MenuBar(await loadMenuBarArt(), barCanvas, {
  grey: () => !realTime,
  marked: () => pauseMark,
  overBar: c => { if (game && art && !pauseMark) renderMenuBarConsole(c, game, art); },
  choose: async (m, item) => {
    if (item === 'pause') togglePause();
    else if (item === 'quit') quit();
    else if (item === 'about') about = new AboutDialog(await aboutArt, menuBar.art.menus.apple.box, [(W - 640) / 2, (H + 20 - 480) / 2]);
    else if (item === 'default') { localStorage.setItem('gridz.controls', JSON.stringify(DEFAULT_CONTROLS)); chooseControls([...DEFAULT_CONTROLS]); }
    else if (item === 'custom') { const t = savedControls(); chooseControls(t); controlsDialog = new ControlsDialog(await controlsArt, t.slice(), menuBar.art.menus.controls.box, [(W - 640) / 2, (H + 20 - 480) / 2]); }
  },
});
function closeAbout() { about = null; refresh(); }
// Refresh: a game that does not run passes now redraws its picture.
function refresh() { if (game && paused && !still && game.frame > 0) { drawGame(); renderConsole(ctx, game, art, ui); } }

function showLoading() { renderLoading(ctx, loadingPicture); loadingShown = true; }
// UpdateMacCursor (cursor.js): what shows under the mouse on the current screen.
function cursorShape() {
  if (loadingShown) return 'wait';
  // A modal dialog stops the passes, so the help line keeps what it showed.
  if (about || controlsDialog || nameDialog) return 'arrow';
  const screen = menu ?? setup ?? custom ?? saved;
  if (screen) screen.hover = null;
  if (titleSeq || !pointer) return 'arrow';
  const p = pointer;
  const hit = menu ? menu.hit(menuArt, p) : setup ? setup.hit(setupArt, p) : prefs ? prefs.hit(prefsArt, optionsMonitor(prefsArt, prefs), p)
    : help ? help.hit(helpArt, p) : custom ? custom.hit(customArt, customBoard(customArt, custom), p) : saved ? saved.hit(savedArt, p) : undefined;
  // CheckHelpLine reads the same hovered Thing.
  if (screen) screen.hover = hit;
  // CheckHelpLine shows the hovered control's text, which takes an id when it is the longest yet.
  if (frontIds) {
    if (menu) frontIds.helpText(helpLine(menu, 'menu', menuArt.hoverHelp, menuArt.helpLine));
    else if (setup) frontIds.helpText(helpLine(setup, 'setup', setupArt.setupHover, setupArt.helpLine));
    else if (custom) frontIds.helpText(helpLine(custom, 'custom', customArt.customHover, customArt.customHelp));
    else if (saved) frontIds.helpText(helpLine(saved, 'saved', savedArt.savedHover, savedArt.savedHelp));
  }
  if (hit !== undefined) return hit ? 'hand' : 'arrow';
  if (game && !game.options) {
    const m = /** @type {[number, number]} */ ([p[0], p[1] + MENU_BAR]);
    if (game.result && summaryButtons(game, art).some(b => p[0] >= b.left && p[0] < b.left + b.img.width && p[1] >= b.top && p[1] < b.top + b.img.height)) return 'hand';
    if (paletteButtonAt(game.palette, m, game.view)) return 'hand';
    if (inView(m, game.view)) return 'none';
  }
  return 'arrow';
}

function frame() {
  macCursor.show(cursorShape(), Math.floor((performance.now() * 60) / 1000));
  if (titleSeq || game || menu || setup || prefs || help || custom || saved) loadingShown = false;
  menuBar.draw();
  // MenuSelect keeps the event loop while a menu is down: nothing runs or redraws until it closes.
  if (menuBar.open) { requestAnimationFrame(frame); return; }
  if (about) { about.draw(ctx); requestAnimationFrame(frame); return; }
  if (controlsDialog) { controlsDialog.draw(ctx); requestAnimationFrame(frame); return; }
  if (titleSeq) {
    const now = Math.floor(((performance.now() - titleT0) * 60) / 1000);
    titleSeq.advance(now - titleLast);
    titleLast = now;
    if (titleSeq.done) endTitle();
    else { renderTitle(ctx, title, titleSeq, art); requestAnimationFrame(frame); return; }
  }
  if (menu || setup || prefs || help || custom || saved) {
    const now = Math.floor(((performance.now() - menuT0) * 60) / 1000);
    // The keys down since the last pass, as the game reads them (keys()).
    const down = now > menuLast ? menuKeys() : new Set();
    // CheckArrowKeys: the control table's ↑ and ↓.
    const up = down.has(controls[CTL.UP]), dn = down.has(controls[CTL.DOWN]);
    if (saved) { saved.advance(now - menuLast, up, dn); renderSaved(ctx, art, savedArt, saved); }
    else if (custom) {
      // CheckArrowKeys: each pass with ↑ or ↓ down steps the token count.
      for (const [k, n] of /** @type {[boolean, number][]} */ ([[up, 1], [dn, -1]])) if (k) custom.addTokens(n * (optionKey ? 10 : 1));
      custom.advance(now - menuLast); renderCustom(ctx, art, customArt, custom);
    }
    else if (menu) { menu.advance(now - menuLast); renderMenu(ctx, art, menuArt, menu); }
    else if (prefs) { prefs.advance(now - menuLast); renderOptionsScreen(ctx, prefsArt, prefs); }
    else if (help) { if (!renderHelp(ctx, art, helpArt, help, now)) showLoading(); }
    else renderSetup(ctx, art, setupArt, setup);
    if (nameDialog) { nameDialog.advance(now - menuLast); renderNameDialog(ctx, art, nameDialog); }
    menuLast = now;
    requestAnimationFrame(frame); return;
  }
  if (game && !paused) {
    let input;
    if (replaying) {
      input = replaying.frames[replaying.i++];
      if (!input) { replaying = null; $('#message').textContent = 'Replay finished'; }
    } else {
      const now = ticks();
      input = { now, mouse };
      if (click) input.click = click;
      if (down) input.down = true;
      if (nextLevel) { input.nextLevel = {}; nextLevel = false; ui.selected = null; }
      const k = keys();
      if (k.length) input.keys = k;
      if (pendingControls) { input.controls = pendingControls; pendingControls = null; }
      click = null;
      recorder.push(input);
    }
    if (input) {
      if (input.nextLevel) sound.useSet(SET.MAIN); // StartGame
      // The pass draws at the original's render point, after the updates and before the clicks,
      // the tool and the doors take effect (Game.step's draw).
      game.step(input, drawGame);
      drewPass = true;
      if (game.frame > 0 && !game.options) renderConsole(ctx, game, art, ui);
      for (const e of game.events) {
        // inScene is false for a StartSoundEffectIfInScene whose Thing the camera has not woken.
        if (e.type === 'sound' && e.inScene !== false) sound.play(e.id);
        else if (e.type === 'soundSet') sound.useSet(e.id);
        else if (e.type === 'quit') toTitle();
      }
      game.events.length = 0;
      // ShowGameSummery after a win: the save file moves on a level and keeps what this one
      // banked and chose (WriteSavedGameData).
      if (campaign && game.result?.winner === 1 && !savedWins.has(game.board)) {
        savedWins.add(game.board);
        const h = game.human;
        Object.assign(campaign, { level: game.level + 1, tokens: (h.tokens + h.tokensCaptured) << 16 >> 16,
          robots: game.robotChoices.slice(), aiType: game.aiType, timedPosts: game.timedPosts, blips: game.blips });
        writeSave(campaign);
      }
    }
  }
  if (game && !still) {
    // Between passes (paused, or a finished replay) the screen keeps the last pass's picture.
    if (!drewPass && game.frame === 0) showLoading();
    drewPass = false;
    if (paused) drawPaused(ctx, menuBar.art);
    $('#tick').textContent = `frame ${game.frame} · tick ${game.lastTime} · dt ${game.dt} · draws ${game.rng.draws}`;
  }
  requestAnimationFrame(frame);
}
let drewPass = false;
// One pass's picture, drawn from inside Game.step at its render point.
function drawGame() {
  ui.selected = engineSelection();
  ui.down = replaying ? !!replaying.frames[replaying.i - 1]?.down : down;
  // Until a level's first pass the original still shows the loading picture (level18-1 9690).
  if (game.frame === 0) showLoading();
  else if (game.options) {
    // The robot options screen's art loads the first time it shows.
    optionsArt ??= loadOptionsArt().then(a => { optionsArt = a; });
    if (optionsArt instanceof Promise) showLoading();
    else renderOptions(ctx, game, art, optionsArt);
  } else renderView(ctx, game, art, ui);
}

function canvasPoint(e) {
  const r = canvas.getBoundingClientRect();
  return [(e.clientX - r.left) * (W / r.width), (e.clientY - r.top) * (H / r.height)];
}
canvas.addEventListener('mousemove', e => {
  const [sx, sy] = canvasPoint(e);
  mouse = [Math.floor(sx), Math.floor(sy) + MENU_BAR];
  pointer = [sx, sy];
});
canvas.addEventListener('mouseleave', () => { pointer = null; });
addEventListener('mouseup', e => {
  down = false;
  const [sx, sy] = canvasPoint(e);
  if (about) { if (about.release([sx, sy])) closeAbout(); return; }
  if (controlsDialog) { const b = controlsDialog.release([sx, sy]); if (b) closeControls(b); return; }
  if (nameDialog) { const b = nameDialog.release([sx, sy]); if (b) closeNameDialog(b); return; }
  if (help) {
    const was = { view: help.view, page: help.page };
    const b = help.release(helpArt, [sx, sy]);
    // How To Play's pages and the hub each make their own text and pictures (front-ids.js).
    if (frontIds && help.view === 'hub' && was.view === 'page') frontIds.screen(FRONT_IDS.helpHub);
    else if (frontIds && help.view === 'page' && help.set === 1066) {
      if (was.view === 'hub' || help.page !== was.page) frontIds.screen(FRONT_IDS.howTo[help.page - 1] ?? 0);
    }
    if (b === 'menu') toMenu();
    else if (b === 'credits') { sound.useSet(SET.TITLE); sound.play(SOUND.ROAR); } // ShowCredits
    return;
  }
  if (prefs) {
    const b = prefs.release(prefsArt, optionsMonitor(prefsArt, prefs), [sx, sy]);
    if (b === 'level') { localStorage.setItem('gridz.fxLevel', String(prefs.level)); sound.setLevel(prefs.level); sound.play(0x697d); }
    else if (b === 'screen') localStorage.setItem('gridz.screenMode', String(prefs.screenMode));
    else if (b === 'done') toMenu();
    return;
  }
  if (saved) {
    const r = saved.release(savedArt, [sx, sy]);
    if (r?.cancel) toMenu();
    else if (r) {
      // CheckSavedGameList then AnotherLevel: no save, or a save past the last level, goes back to
      // the main menu.
      const s = r.ok;
      if (!s || s.level < 0 || s.level >= levels.length) { toMenu(); return; }
      saved = null; campaign = s;
      start(s.level, { tokens: [s.tokens], ...(s.robots.length ? { robotChoices: s.robots } : {}), aiType: s.aiType,
        timedPosts: s.timedPosts, blips: s.blips, look: s.look, texture: gameOptions.texture ?? 0, resume: true });
    }
    return;
  }
  if (custom) {
    const b = custom.release(customArt, customBoard(customArt, custom), [sx, sy], e.altKey);
    if (b === 'ok') { const o = custom.options(); custom = null; campaign = null; start(0, o); ui.custom = true; }
    else if (b === 'cancel') toMenu();
    return;
  }
  if (!setup) return;
  const b = setup.release(setupArt, [sx, sy]);
  if (b === 'ok') {
    const { aiType, timedPosts, blips, look, texture } = setup.options();
    campaign = createSave({ name: setup.name, look, aiType, timedPosts, blips }); // NewSavedGameFile
    setup = null; start(0, { aiType, timedPosts, blips, look, texture });
  }
  else if (b === 'name') nameDialog = new NameDialog();
  else if (b === 'cancel') toMenu();
});

// The engine takes left clicks the way Gridz does: a palette button picks its tool, and a click
// in the view fires the tool at the 3D cursor (a post on the nearest corner, or a robot on your
// tile). With the Select tool, a drag from one of your robots steers it, and a drag from empty
// ground draws the selection rectangle; holding still on a robot opens its command menu.
canvas.addEventListener('mousedown', e => {
  sound.unlock();
  if (about) { if (e.button === 0) about.press(canvasPoint(e)); return; }
  if (controlsDialog) { if (e.button === 0) controlsDialog.press(canvasPoint(e)); return; }
  if (titleSeq) { endTitle(); return; }
  const [sx, sy] = canvasPoint(e);
  // Menu points are window points (the canvas is the window).
  if (menu && e.button === 0) {
    const b = menu.hit(menuArt, [sx, sy]);
    if (b === 'saved') { menu = null; frontIds?.screen(FRONT_IDS.saved, savedArt.savedHelp); menuT0 = performance.now(); menuLast = 0; saved = new SavedGameScreen(listSaves()); }
    else if (b === 'custom') {
      menu = null; menuT0 = performance.now(); menuLast = 0; frontIds?.screen(FRONT_IDS.custom, customArt.customHelp);
      custom = new CustomLevelScreen({ ...gameOptions, boardSize: lastBoardSize, tokens: lastBank ?? paramTokens() });
    }
    else if (b === 'new') {
      menu = null; frontIds?.screen(FRONT_IDS.newGame, setupArt.helpLine);
      setup = new SetupScreen(localStorage.getItem('gridz.name') || 'Player'); frontIds?.nameText(setup.name);
    }
    else if (b === 'quit') { menu = null; toTitle(); }
    else if (b === 'options') { menu = null; frontIds?.screen(FRONT_IDS.options); prefs = new OptionsScreen(fxLevel(), screenMode()); menuT0 = performance.now(); menuLast = 0; }
    else if (b === 'help') { menu = null; frontIds?.screen(FRONT_IDS.helpHub); help = new HelpScreen(); menuT0 = performance.now(); menuLast = 0; }
    return; // Net Play is not ported.
  }
  if (help) { if (e.button === 0) help.pressed = help.hit(helpArt, [sx, sy]); return; }
  if (prefs) { if (e.button === 0) prefs.pressed = prefs.hit(prefsArt, optionsMonitor(prefsArt, prefs), [sx, sy]); return; }
  if (nameDialog) { if (e.button === 0) nameDialog.pressed = nameDialog.hit([sx, sy]); return; }
  if (saved) { if (e.button === 0) saved.pressed = saved.hit(savedArt, [sx, sy]); return; }
  if (custom) { if (e.button === 0) custom.pressed = custom.hit(customArt, customBoard(customArt, custom), [sx, sy]); return; }
  if (setup) { if (e.button === 0) setup.pressed = setup.hit(setupArt, [sx, sy]); return; }
  if (replaying || !game) return;
  // The summary's signs (Game Control 0x353 done, 0x354 next level, 0x355 try again): done is
  // File → Quit's state, method 403 (ClearGame, then ShowChoices), so it shows the main menu, after
  // a loss too, where the original crashes on what the loss left behind (gridz-reference.md);
  // try again replays the level and next level starts the one after.
  if (game.result && !game.options && e.button === 0) {
    const b = summaryButtons(game, art).find(b => sx >= b.left && sx < b.left + b.img.width && sy >= b.top && sy < b.top + b.img.height);
    if (b?.name === 'done') toMenu();
    else if (b && game.custom) toMenu(); // a custom game is one level (AnotherLevel returns false)
    else if (b) nextLevel = true;
    if (b) return;
  }
  mouse = [Math.floor(sx), Math.floor(sy) + MENU_BAR];
  if (e.button === 0) { click = mouse; down = true; }
});
canvas.addEventListener('contextmenu', e => e.preventDefault());

addEventListener('keydown', e => {
  sound.unlock();
  if (about) { if (e.key === 'Enter') closeAbout(); e.preventDefault(); return; }
  if (controlsDialog) { controlsDialog.key(e); if (!e.metaKey) e.preventDefault(); return; }
  if (titleSeq) { endTitle(); return; }
  capsLock = e.getModifierState('CapsLock'); optionKey = e.altKey;
  // The modal dialog takes every key while it is up (ModalDialog).
  if (nameDialog) { const b = nameDialog.key(e); if (b) closeNameDialog(b); e.preventDefault(); return; }
  const code = MAC_KEY[e.code];
  if (code !== undefined && !e.metaKey && !e.ctrlKey) { held.add(code); if (controls.includes(code) || code === KEY.SHIFT) e.preventDefault(); }
  // The File menu's command keys (MenuKey): ⌘P pauses, ⌘Q quits. Ctrl stands in for ⌘.
  if ((e.metaKey || e.ctrlKey) && (e.key === 'p' || e.key === 'q')) { e.preventDefault(); if (e.key === 'p') togglePause(); else quit(); }
});
addEventListener('keyup', e => { capsLock = e.getModifierState('CapsLock'); optionKey = e.altKey; held.delete(MAC_KEY[e.code]); });
addEventListener('blur', () => held.clear());

$('#next').onclick = () => game && start(Math.min(game.level + 1, levels.length - 1));
$('#restart').onclick = () => game && start(game.level);
$('#sound').onchange = e => { sound.enabled = /** @type {HTMLInputElement} */ (e.target).checked; start(game.level); };
$('#save').onclick = () => {
  const a = document.createElement('a');
  a.href = URL.createObjectURL(new Blob([JSON.stringify(recorder)], { type: 'application/json' }));
  a.download = `gridz-level${game.level + 1}.json`;
  a.click();
};
$('#load').onchange = async e => {
  const rep = JSON.parse(await /** @type {HTMLInputElement} */ (e.target).files[0].text());
  game = new Game({ levels, ...rep.header });
  useScreenMode(rep.header.screenMode ?? 4, rep.header.screen);
  setPlayerLooks(art, rep.header.look, rep.header.texture);
  replaying = { frames: rep.frames, i: 0 };
  $('#message').textContent = 'Replaying';
};
$('#verify').onclick = () => {
  const a = runReplay(levels, recorder.toJSON()).frames.at(-1);
  const same = JSON.stringify(a) === JSON.stringify(game.snapshot());
  $('#message').textContent = same ? `Replay matches at frame ${a.frame}` : 'Replay diverged';
};

// ?replay=<url>&tick=<T> loads a replay saved by compare-capture --save-replay, runs the passes
// the capture made whose drawing had finished by its tick T (the next pass had begun), and holds
// that frame, to set beside frames/<T>.png.
// The canvas starts below the Mac menu bar.
const MENU_H = 20;
// Without a pass log, a screenshot shows the last pass whose view copy had finished: the copy
// starts a median two thirds of the way to the next pass (0.44 to 0.88 in selection-3's and
// bullet-seeds-1's logs) and takes a little longer, so take a pass as shown from 3/4 of the way.
const DRAW_AT = 0.75;
async function showCaptureTicks(url, ticks, shot) {
  const rep = await (await fetch(url)).json(), h = rep.header;
  const rng = new Rng(h.seed);
  for (let i = 0; i < (h.menuDraws ?? 0); i++) rng.random('menus');
  game = new Game({ levels, ...h, rng });
  useScreenMode(h.screenMode ?? 4, h.screen);
  setPlayerLooks(art, h.look, h.texture);
  // Every pass renders at once below, so the robot art the scanner ball counts frames in must
  // already be loaded.
  for (let t = 0x28; t <= 0x36; t++) robotLists(art, t);
  await Promise.all(Object.values(art.robots));
  if (h.p2Energy !== undefined) game.players[1].energy = h.p2Energy;
  // The capture's type pokes: purchase n (from 1) makes robotTypes[n] instead of the tool's robot.
  if (h.robotTypes) {
    const buy = game.playerMakeRobot.bind(game);
    let n = 0;
    game.playerMakeRobot = (type, ...rest) => buy(h.robotTypes[++n] ?? type, ...rest);
  }
  // Render every pass, as the live loop does: the palette doors and Green Dots step once per draw.
  // With the capture's passes.jsonl (rep.shots), each window rect the original copies (the view,
  // the radar, each Console piece) shows the pass that last copied it, so render through the
  // latest of them and put back each rect as its own pass drew it. Without it, use DRAW_AT. One run composes every tick asked for.
  const shots = ticks.map(tick => {
    const rects = (rep.shots?.[tick] ?? []).map(([top, left, bottom, right, pass, rows]) => {
      const y = Math.max(0, top - MENU_H), h = Math.min(bottom - MENU_H, H) - y, x = Math.max(0, left), w = Math.min(right, W) - x;
      // A copy still running shows `rows` rows of its pass over the pass before.
      return { x, y, w, h, pass, img: null, rows: rows === undefined ? undefined : Math.max(0, Math.min(h, rows - (y - (top - MENU_H)))), prev: null };
    }).filter(r => r.w > 0 && r.h > 0);
    let last = rects.length ? Math.max(...rects.map(r => r.pass)) : undefined;
    if (last === undefined) for (const [i, f] of rep.frames.entries()) if (f.tick + DRAW_AT * (rep.frames[i + 1]?.tick - f.tick) <= tick) last = f.tick;
    return { tick, rects, last };
  });
  const end = Math.max(...shots.map(s => s.last ?? -Infinity));
  let levelStart = -Infinity;
  for (const [i, f] of rep.frames.entries()) {
    if (f.tick > end) break;
    // A capture that pokes what its texts show (digits-1) lists the strings with the tick each was
    // set: [tick, 'level' | 'tokens' | 'values', text or texts]. A pass shows those set before it.
    for (const [t, key, text] of h.texts ?? []) if (t < f.tick) (ui.texts ??= {})[key] = text;
    game.step(f, () => { ui.selected = engineSelection(); ui.down = !!f.down; renderView(ctx, game, art, ui); });
    // The coil gauges copy to the window before the ball (BALL_RECT), so where a gauge's rect
    // overlaps the ball's, a screenshot showing the gauge from a later pass than the ball shows the
    // gauge's own pixels (selection-3 12305: the top gauge's corner at (524, 19)).
    let preBall = null;
    ui.beforeBall = c => { preBall = c.getImageData(BALL_RECT.x, BALL_RECT.y, BALL_RECT.w, BALL_RECT.h); };
    renderConsole(ctx, game, art, ui);
    ui.beforeBall = undefined;
    if (f.nextLevel) levelStart = f.tick;
    game.events.length = 0;
    for (const s of shots) {
      for (const r of s.rects) {
        if (r.pass === f.tick) {
          r.img = ctx.getImageData(r.x, r.y, r.w, r.h);
          if (preBall && r.y < BALL_RECT.y + BALL_RECT.h && r.y + r.h > BALL_RECT.y && r.x < BALL_RECT.x + BALL_RECT.w && r.x + r.w > BALL_RECT.x && r.x < BALL_RECT.x) {
            for (let y = Math.max(r.y, BALL_RECT.y); y < Math.min(r.y + r.h, BALL_RECT.y + BALL_RECT.h); y++) {
              for (let x = Math.max(r.x, BALL_RECT.x); x < Math.min(r.x + r.w, BALL_RECT.x + BALL_RECT.w); x++) {
                const i = ((y - r.y) * r.w + x - r.x) * 4, j = ((y - BALL_RECT.y) * BALL_RECT.w + x - BALL_RECT.x) * 4;
                for (let k = 0; k < 4; k++) r.img.data[i + k] = preBall.data[j + k];
              }
            }
          }
        }
        if (r.rows !== undefined && rep.frames[i + 1]?.tick === r.pass) r.prev = ctx.getImageData(r.x, r.y, r.w, r.h);
      }
      if (f.tick !== s.last) continue;
      // Later copies cover earlier ones, such as the whole window the first pass copied.
      const frame = ctx.getImageData(0, 0, W, H);
      // A new level's first pass copies the whole window, so nothing from the level before shows.
      for (const r of s.rects.toSorted((p, q) => p.pass - q.pass)) {
        if (!r.img || r.pass < levelStart) continue;
        if (r.prev) ctx.putImageData(r.prev, r.x, r.y);
        ctx.putImageData(r.img, r.x, r.y, 0, 0, r.w, r.rows ?? r.h);
      }
      // Leaving a level's summary draws the loading picture until the next level's first pass (hacker-1 14400).
      if (rep.frames[i + 1]?.nextLevel) showLoading();
      await shot(s.tick, ctx, s.rects, rep.frames.filter(g => g.tick <= s.tick && g.mouse).pop()?.mouse, rep.frames.find(g => g.tick > s.tick && g.mouse)?.mouse);
      if (ticks.length > 1) ctx.putImageData(frame, 0, 0);
    }
  }
}
// The red ball's window rect in the Console, mode 4 (hacker-1 console-draws.jsonl: (39, 524, 139, 624)).
const BALL_RECT = { x: 524, y: 39 - MENU_H, w: 100, h: 100 };
// The Mac's pointers, CURS 2000 (arrow), 2050 (hand) and the busy ball's 6520-6527 (acur, shown
// while a level loads or its summary draws: hacker-1 12900, 14400): 16 rows of data, then of mask.
const MAC_POINTERS = [
  ['000040006000700078007c007e007f007f807c006c0046000600030003000000', 'c000e000f000f800fc00fe00ff00ff80ffc0ffe0fe00ef00cf00878007800380'],
  ['03000480048004800480048064f894ac4caa240a240210020802080404040404', '03000780078007800780078067f8f7fc7ffe3ffe3ffe1ffe0ffe0ffc07fc07fc'],
  ['07c01f303f087f047f04ff02ff02fffe81fe81fe41fc41fc21f819f007c00000', '07c01ff03ff87ffc7ffcfffefffefffefffefffe7ffc7ffc3ff81ff007c00000'],
  ['07c01ff03fc87fc47f84bf828f02838281e283fa43fc47fc27f81ff007c00000', '07c01ff03ff87ffc7ffcfffefffefffefffefffe7ffc7ffc3ff81ff007c00000'],
  ['07c01ff03ff85ff44fe487c283828102838287c24fe45ff43ff81ff007c00000', '07c01ff03ff87ffc7ffcfffefffefffefffefffe7ffc7ffc3ff81ff007c00000'],
  ['07c01ff027f847fc43fc83fa81e283828f02bf827f847fc43fc81ff007c00000', '07c01ff03ff87ffc7ffcfffefffefffefffefffe7ffc7ffc3ff81ff007c00000'],
  ['07c019f021f841fc41fc81fe81fefffeff02ff027f047f043f081f3007c00000', '07c01ff03ff87ffc7ffcfffefffefffefffefffe7ffc7ffc3ff81ff007c00000'],
  ['07c018302078407c40fcf0fefdfefffeff7efe1e7e047c043c08183007c00000', '07c01ff03ff87ffc7ffcfffefffefffefffefffe7ffc7ffc3ff81ff007c00000'],
  ['07c018302008701c783cfc7efefefffefefefc7e783c701c2008183007c00000', '07c01ff03ff87ffc7ffcfffefffefffefffefffe7ffc7ffc3ff81ff007c00000'],
  ['07c018303c087c047e04fe1eff7efffefdfef0fe40fc407c2078183007c00000', '07c01ff03ff87ffc7ffcfffefffefffefffefffe7ffc7ffc3ff81ff007c00000'],
].map(([d, m]) => ({ data: d.match(/..../g).map(h => parseInt(h, 16)), mask: m.match(/..../g).map(h => parseInt(h, 16)) }));
// The pixels of rows 0 to `rows` where screenshot `a` and our frame `b` differ at 5 bits per
// channel, leaving out the Mac's pointer, and their clusters: pixels whose 8 × 8 cells touch, as
// [left, top, right, bottom, pixels, 'console' | 'view'] in window coordinates, largest first.
function diffClusters(a, b, pointer, rows, top) {
  const px = [], cells = new Map();
  for (let y = 0; y < rows; y++) for (let x = 0; x < W; x++) {
    const i = (y * W + x) * 4;
    if ((a[i] >> 3) === (b[i] >> 3) && (a[i + 1] >> 3) === (b[i + 1] >> 3) && (a[i + 2] >> 3) === (b[i + 2] >> 3)) continue;
    if (pointer(x, y)) continue;
    px.push(y * W + x);
    const key = (y >> 3) * 1000 + (x >> 3);
    if (!cells.has(key)) cells.set(key, []);
    cells.get(key).push(x, y);
  }
  const clusters = [];
  for (const start of cells.keys()) {
    if (!cells.has(start)) continue;
    const c = [Infinity, Infinity, -1, -1, 0], todo = [start];
    while (todo.length) {
      const key = todo.pop(), xy = cells.get(key);
      if (!xy) continue;
      cells.delete(key);
      for (let j = 0; j < xy.length; j += 2) {
        c[0] = Math.min(c[0], xy[j]); c[1] = Math.min(c[1], xy[j + 1]); c[2] = Math.max(c[2], xy[j]); c[3] = Math.max(c[3], xy[j + 1]); c[4]++;
      }
      for (const d of [-1001, -1000, -999, -1, 1, 999, 1000, 1001]) if (cells.has(key + d)) todo.push(key + d);
    }
    clusters.push([...c, c[1] < top ? 'console' : 'view']);
  }
  return { px, clusters: clusters.sort((p, q) => q[4] - p[4]) };
}
// ?replay=<url>&tick=<T> holds the frame for tick T. ?replay=<url>&sweep=<capture> composes every
// tick in the capture's shots and counts the pixels that differ from its frames/<T>.png at the 5
// bits per channel the capture window keeps, over the Console (the rows above the view) and the view.
async function sweepCapture(url, cap) {
  const rep = await (await fetch(url)).json(), out = {}, kept = {};
  globalThis.sweep = out;
  const frameImage = async tick => {
    const img = new Image();
    img.src = `../harness/captures/${cap}/frames/${String(tick).padStart(6, '0')}.png`;
    await img.decode();
    return img;
  };
  // A kept tick's picture as a PNG data URL: ours, the original's, and the original's dimmed with
  // the differing pixels in red, side by side.
  globalThis.sweepPicture = async tick => {
    const k = kept[tick];
    if (!k) return null;
    const p = new OffscreenCanvas(3 * W, H), c = p.getContext('2d');
    c.drawImage(await createImageBitmap(k.png), 0, 0);
    const img = await frameImage(tick);
    c.drawImage(img, W, -MENU_H);
    c.globalAlpha = 0.35; c.drawImage(img, 2 * W, -MENU_H); c.globalAlpha = 1;
    const m = c.getImageData(2 * W, 0, W, H);
    for (const i of k.px) { m.data[4 * i] = 255; m.data[4 * i + 1] = 0; m.data[4 * i + 2] = 0; m.data[4 * i + 3] = 255; }
    c.putImageData(m, 2 * W, 0);
    const r = new FileReader();
    r.readAsDataURL(await p.convertToBlob());
    await new Promise(ok => { r.onload = ok; });
    return r.result;
  };
  const ticks = Object.keys(rep.shots ?? {}).map(Number).sort((a, b) => a - b);
  await showCaptureTicks(url, ticks, async (tick, c, rects, mouse, next) => {
    const img = await frameImage(tick);
    const o = new OffscreenCanvas(W, H).getContext('2d');
    o.drawImage(img, 0, -MENU_H);
    const a = o.getImageData(0, 0, W, H).data;
    // The Mac's own pointer is not the game's to draw. It is one of MAC_POINTERS, whose shape
    // changes passes after the mouse moves (selection-3 12353 still shows the hand over the view),
    // and the screenshot catches it on the mouse's way between two passes'
    // readings, which the Mac's acceleration bends (selection-3 12346). So find it in the
    // screenshot: its black data and white mask pixels, near those readings.
    const masked = new Uint8Array(W * H);
    if (mouse) {
      const to = next ?? mouse, wy = [mouse[1] - MENU_H, to[1] - MENU_H];
      const x0 = Math.min(mouse[0], to[0]) - 80, x1 = Math.max(mouse[0], to[0]) + 80, y0 = Math.min(...wy) - 80, y1 = Math.max(...wy) + 80;
      for (const { data, mask } of MAC_POINTERS) {
        for (let py = y0; py <= y1; py++) for (let px = x0; px <= x1; px++) {
          let n = 0, dark = 0, ok = true;
          for (let r = 0; r < 16 && ok; r++) for (let q = 0; q < 16; q++) {
            const bit = 0x8000 >> q, black = data[r] & bit, x = px + q, y = py + r;
            if (!(mask[r] & bit) || x < 0 || y < 0 || x >= W || y >= H) continue;
            const k = (y * W + x) * 4, v = (a[k] >> 3) + (a[k + 1] >> 3) + (a[k + 2] >> 3);
            if (black ? v !== 0 : v !== 93) { ok = false; break; }
            n++; if (black) dark++;
          }
          // A pointer cut off by the window's edge shows only some rows (selection-3 12418: five).
          if (!ok || n < 12 || dark < 3 || n - dark < 3) continue;
          for (let r = 0; r < 16; r++) for (let q = 0; q < 16; q++) {
            const x = px + q, y = py + r;
            if (mask[r] & (0x8000 >> q) && x >= 0 && y >= 0 && x < W && y < H) masked[y * W + x] = 1;
          }
        }
      }
    }
    const pointer = (x, y) => masked[y * W + x] === 1;
    // A copy still running at the screenshot shows only its first rows, and the pass log fixes that
    // row only loosely: the view's copy runs from about 2300 to 3900 instructions a row
    // (bullet-seeds-1 12219 and 12220), and a narrow Console piece's rows cost several times their
    // width's share (the scanner ball at 10909). So take the split, up to twice the estimate, that
    // fits best. The copy runs left to right along a row, so the screenshot can also catch it partway
    // along the row after the split (selection-3: 30 shots differ only along one such row, such as
    // 12365's row 165, x 83 to 114); take the column that fits best there too.
    for (const r of rects) {
      if (!r.prev || r.rows === undefined) continue;
      const miss = (d, x, y) => {
        const i = (y * r.w + x) * 4, j = ((r.y + y) * W + r.x + x) * 4, p = d.data;
        return ((a[j] >> 3) !== (p[i] >> 3) || (a[j + 1] >> 3) !== (p[i + 1] >> 3) || (a[j + 2] >> 3) !== (p[i + 2] >> 3)) && !pointer(r.x + x, r.y + y) ? 1 : 0;
      };
      const rowDiff = d => Array.from({ length: r.h }, (_, y) => {
        let n = 0;
        for (let x = 0; x < r.w; x++) n += miss(d, x, y);
        return n;
      });
      const oldRows = rowDiff(r.prev), newRows = rowDiff(r.img);
      const hi = Math.min(r.h, 2 * r.rows + 2);
      let best = null;
      for (let rows = 0; rows <= hi; rows++) {
        let n = newRows.slice(0, rows).reduce((p, q) => p + q, 0) + oldRows.slice(rows).reduce((p, q) => p + q, 0), cols = 0;
        for (let x = 0, d = 0, low = 0; rows < r.h && x < r.w; x++) {
          d += miss(r.img, x, rows) - miss(r.prev, x, rows);
          if (d < low) { n += d - low; low = d; cols = x + 1; }
        }
        if (!best || n < best.n) best = { n, rows, cols };
      }
      c.putImageData(r.prev, r.x, r.y);
      c.putImageData(r.img, r.x, r.y, 0, 0, r.w, best.rows);
      if (best.cols) c.putImageData(r.img, r.x, r.y, 0, best.rows, best.cols, 1);
    }
    // The view's rows count as the view (in mode 4 with the two black rows under it); what lies
    // below them in the larger modes is the Mac's Control Strip. The game never draws in those two
    // rows, so only black counts there: a click on the Control Strip can leave its edge behind
    // (play-1 14490 to 16440, after the click at 13478).
    const [top, bottom] = viewRows(), b = c.getImageData(0, 0, W, H).data;
    for (let y = bottom; y < Math.min(H, bottom + 2); y++) for (let x = 0; x < W; x++) {
      const i = (y * W + x) * 4;
      if (a[i] | a[i + 1] | a[i + 2]) { b[i] = a[i]; b[i + 1] = a[i + 1]; b[i + 2] = a[i + 2]; }
    }
    const { px, clusters } = diffClusters(a, b, pointer, Math.min(H, bottom + 2), top);
    const console_ = px.filter(i => i < top * W).length, view = px.length - console_;
    out[tick] = { total: console_ + view, console: console_, view, clusters };
    // &keep keeps each composed frame, for reading back with toDataURL.
    if (params.has('keep')) { const k = document.createElement('canvas'); k.width = W; k.height = H; k.getContext('2d').drawImage(c.canvas, 0, 0); (globalThis.frames_ ??= {})[tick] = k; }
    // game/tools/sweep.mjs reads differing frames back through sweepPicture: up to 200 of them,
    // kept as PNGs with their differing pixels.
    else if (px.length && Object.keys(kept).length < 200) {
      const k = new OffscreenCanvas(W, H);
      k.getContext('2d').putImageData(new ImageData(b, W, H), 0, 0);
      kept[tick] = { png: await k.convertToBlob(), px };
    }
    $('#message').textContent = `Sweep ${Object.keys(out).length}/${ticks.length}`;
  });
  paused = true; still = true;
  $('#message').textContent = 'Sweep done';
}
if (params.has('sweep')) { await sweepCapture(params.get('replay'), params.get('sweep')); }
else if (params.has('replay')) {
  const tick = Number(params.get('tick') ?? Infinity);
  await showCaptureTicks(params.get('replay'), [tick], () => {});
  paused = true; still = true;
  $('#message').textContent = `Capture tick ${tick}`;
}
else if (!titleSeq) start(firstLevel);
requestAnimationFrame(frame);
