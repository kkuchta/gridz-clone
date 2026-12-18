// The object id counter before a game starts. Every GDCObject the front end makes takes an id
// from the counter the game then uses (GetNextObjectID @ 0x10008df0), so a live game reaches
// level 1 with the original's counter only if the screens before it take as many ids
// (collisions.md "Object ids", the front-end table, from play-1's, menus-1's and menus-2's
// frontend-object-ids.jsonl). Each count includes the screen's default help text.
export const FRONT_IDS = {
  launch: 291,   // the opening screens, the title (176 to its last step) and the first main menu
  menu: 115,     // each later return to the main menu: Quit, Done, DONE or Cancel
  newGame: 71,   // the player setup screen; its OK makes nothing before level setup
  options: 33,
  helpHub: 60,   // also when Done on a page returns to it
  saved: 185,    // with an empty list
  custom: 105,
  // How To Play (STR# set 1066): each page's count, the first, then each Next; the last is the
  // ad. Previous rebuilds the page it lands on, so it takes that page's count (one sample: from
  // the ad back to the 92 page).
  howTo: [76, 84, 89, 77, 117, 84, 83, 106, 134, 160, 113, 88, 101, 89, 81, 79, 92, 68, 92, 31],
};
// Not measured yet, so they take none: the other Help sets, the About and custom-keys dialogs, a
// Saved Game list with entries, resuming a saved game and the title shown again after Quit.

// TextBackground::SetText @ 0x10090830 rebuilds its buffer, taking 1 id, when the new text is
// longer than the text the buffer was last built for. Each screen builds its help line anew
// (its default text is in the screen's count), and the player screen's name line is built for
// its 34-character template.
const NAME_TEMPLATE = 'This is a long string to make sure'.length;

export class FrontIds {
  constructor() {
    this.next = 1;      // the first object made gets id 1
    this.line = 0;      // the length the current screen's help line was built for
    this.name = NAME_TEMPLATE;
  }
  take(n) { this.next = (this.next + n) & 0x7fff; }
  // A new screen: its count, and a help line built for its default text.
  screen(n, defaultText = '') { this.take(n); this.line = defaultText.length; this.name = NAME_TEMPLATE; }
  // The help line shows `text` (a hovered control's help).
  helpText(text) { if (text.length > this.line) { this.line = text.length; this.take(1); } }
  // The player's name line shows `text`.
  nameText(text) { if (text.length > this.name) { this.name = text.length; this.take(1); } }
  // Leaving a game: the game's counter carries on into the front end.
  leaveGame(game) { this.next = game.world.nextId; }
}
