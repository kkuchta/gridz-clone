// The object id counter before a game starts. Every GDCObject the front end makes takes an id
// from the counter the game then uses (GetNextObjectID @ 0x10008df0), so a live game reaches
// level 1 with the original's counter only if the screens before it take as many ids.
// Counts from menus-2's object-ids.jsonl, which logs every id from launch (⌘O, New Game, OK):
// - launch to the title's last step: ids 1-176 (each timed title step takes 2 of them);
// - the main menu: 177-291 (114 to build it and 1 more whose cause is unknown);
// - New Game to the player screen: 292-362; OK makes nothing, so level 1's setup starts at 363;
// - Quit from a game to the main menu: 116 (1817-1932), and the menu shown after it none.
// Not measured yet, so they take none: Custom Level, Saved Game, Options and Help screens, the
// About and custom-keys dialogs, a title cut short, a return to the menu from another screen,
// and the help-line changes as the pointer crosses buttons, which may explain why play-1 and
// hacker-1 reach level 1 at 364 on the same clicks.
export const FRONT_IDS = { title: 176, menu: 115, newGame: 71, quit: 116 };

export class FrontIds {
  constructor() { this.next = 1; } // the first object made gets id 1
  take(n) { this.next = (this.next + n) & 0x7fff; }
  // The title's end, through building the main menu.
  launch() { this.take(FRONT_IDS.title + FRONT_IDS.menu); }
  newGame() { this.take(FRONT_IDS.newGame); }
  // Quit or a finished game back to the main menu: the game's counter carries on.
  leaveGame(game) { this.next = game.world.nextId; this.take(FRONT_IDS.quit); }
}
