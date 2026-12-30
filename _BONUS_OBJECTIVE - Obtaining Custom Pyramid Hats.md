# BONUS OBJECTIVE - Obtaining Custom Pyramid Hats #
| | |
|---|---|
| **Difficulty** | — _(unlisted easter egg)_ |
| **Category** | Web — hidden functionality |
| **Flag / Answer** | `polkadot`, `candycane`, `disco` |
| **Tools** | Browser dev-tools, Claude (Opus 5.6) |
| **Weakness (CWE)** | [CWE-602 — Client-Side Enforcement of Server-Side Security](https://cwe.mitre.org/data/definitions/602.html) |

[Direct Link](https://hat-stand.2026.holidayhackchallenge.com/)

## OBJECTIVE : ##
This one isn't listed as an objective. Wombley Cube's Hat Stand lets you pick one of six pyramid hats for your avatar: emerald, gold, sapphire, ruby, amethyst or stone. I had a hunch that there might be more hats than the ones on the table.

#  

## PROCEDURE : ##
Selecting a hat while watching the Network tab in Chrome DevTools shows a POST to `/api/hat` with a simple JSON payload, where `rid` is the ticket that identifies my session:

```json
{"rid":"<my-rid>","color":"emerald"}
```

The server responds with:

```json
{"color":"emerald","effect":"hat-pyramid_emerald","ok":true,"uid":"<my-uid>"}
```

The color is just a string sent by the browser, so the next step was to find out which other values the server might accept.

#### Finding the clues in app.js ####

The source of `/static/app.js` only lists the six hats on the table, but one of the comments gives the game away: it says that **"the world accepts a few ids this stand never displays"**. There is also a special line for Wombley if you turn up wearing a hat that he doesn't have on display:

> "Where did you get THAT? That is not from my table… keep your voice down and enjoy it."

So there are definitely hidden hats - we just need their names.

#### Finding the names in styles.css ####

I first tried guessing with a short list of 16 festive names such as `ice`, `diamond` and `rainbow`, but the server rejected every one of them with `{"error":"invalid color","ok":false}`.

The page also needs to know how to draw each hat, so I listed all of the hat styles in the stylesheet by running this in the DevTools console:

```javascript
const css = await (await fetch('/static/styles.css')).text();
console.log([...new Set(css.match(/style-[\w-]+/g))]);
```

This returned eight styles, three of which are not on the table:

```
['style-emerald', 'style-gold', 'style-ruby', 'style-sapphire', 'style-amethyst', 'style-polkadot', 'style-candycane', 'style-disco']
```

A comment in the same file describes them as **"Back-room stock"** that Wombley only trades to travelers who ask for one by name.

#### Asking for a hat by name ####

All that's left is to send the same POST request with one of the hidden names. This can be done from the DevTools console, but the hat stand must be opened from inside the game. That adds your session ticket to the page URL as either `rid` or `id`; without it the server responds with `{"error":"missing rid","ok":false}`.

```javascript
const params = new URLSearchParams(location.search);
const rid = params.get('rid') || params.get('id');
const r = await fetch('/api/hat', {
  method: 'POST',
  headers: {'Content-Type': 'application/json'},
  body: JSON.stringify({ rid, color: 'disco' })
});
console.log(await r.text());
```

Replace `disco` with `polkadot` or `candycane` to get the other two. The server accepted all three names, and the hats can now be worn in the game! 🎩

#### Lessons Learned ####

Leaving an option out of the user interface doesn't stop anyone from requesting it. The server does check that the color is a valid one, but not whether it was actually offered to the player. If the hidden hats were meant to be restricted, that check would need to happen on the server.

It's also a good reminder to read a page's own files before guessing. The stylesheet and a couple of left-over comments gave away all three names, while 16 guesses found none.


 #
[<<< Previous Objective (BONUS - NemetwIISt: Security Desk)](_BONUS%20OBJECTIVE%20-%20NemetwIISt%20-%20Security%20Desk.md)|.........................................................| .|
:-|--|-:
