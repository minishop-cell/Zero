# ZERO — The Descent

Browser-playable third-person dark fantasy action RPG prototype, built with Three.js. The playable sample is [`index.html`](index.html); it needs an internet connection to load Three.js from jsDelivr.

## Try it

After GitHub Pages finishes its first deployment, play at:

**https://minishop-cell.github.io/Zero/**

For local testing, open `index.html` in a recent browser with internet access, or run a local static server from the repository root (for example `python3 -m http.server 8000`) and visit `http://localhost:8000`.

## Controls

- WASD / arrow keys: move; Shift: sprint
- Drag the mouse: orbit the follow camera
- J or Space: sword attack; K: dodge
- 1: Sword Aura (unlocks at level 299)
- 2: Frost Nova (unlocks at level 295)
- 3: Meteor (unlocks at level 290)
- Touchscreen: left-side movement pad and skill buttons

## GitHub Pages

The included Actions workflow publishes `index.html` to GitHub Pages when it changes on `main`. Enable Pages in **Settings → Pages → Build and deployment → Source: GitHub Actions** if it is not already enabled. The first deployment can take a few minutes; its status and final URL appear under the repository's Actions tab.

## Prototype scope

The sample includes a forest scene, third-person movement/camera, procedural stylized hero and enemies, melee hit detection, three skills, enemy pursuit/attacks, health, and a first hunt. It is a single-player prototype, not an MMORPG. Art is generated from code rather than production anime models or hand-authored assets; the browser build does not use or require Unreal Engine.

`Zero.uproject` and `Source/` are an earlier Unreal Engine C++ experiment and are not used by the browser game.
