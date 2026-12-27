# F7 menu guide

**English** · [Português (Brasil)](menu.pt-BR.md) · [Installation](../README.md)

Start **Play with F7.sh**, **Play with graphics.sh**, **Play Realistic.sh** or **Play Realistic+.sh**. All launchers support the same menu. Versions 1.3 and 1.4 Beta handle saves natively. F7 supplies the `open_memstream` compatibility fix only for 1.2.1 Beta.

## Gamepad on 1.4 Beta

All five F7 executables automatically use the first connected XInput controller. Xbox 360 compatible pads work through Wine. Start with the sticks centered and the triggers released. You can switch between the controller, keyboard and mouse during play. On a disconnect or focus change, F7 releases the controller inputs. Let the sticks and buttons return to neutral before resuming.

Tap **Back / View** to open F7. Choose **Gamepad** to check the connection, choose a camera sensitivity, invert vertical look or reset the gamepad settings. Hold Back for combinations. Press it before the second button.

| Control | On foot | Vehicle |
| --- | --- | --- |
| Left stick | Move in any direction. Tilt partway to move slowly. | Steer. Push up or down to climb or descend in aircraft. |
| Right stick | Look around | Orbit the vehicle |
| LT / RT | Aim / fire | Brake or reverse / accelerate. Hold both for a burnout. |
| LB / RB | Previous / next weapon | Aim / fire |
| A | Jump | Handbrake or drift |
| B | Ride as passenger | Vehicle special |
| X / Y | Interact / enter | Interact / exit or respawn in a race |
| Left stick click | Sprint | Turbo when enabled in F7 |
| Right stick click | Special action | Recenter the camera in local play |
| D-pad left / right | Previous / next weapon | Previous / next weapon |
| D-pad up / down | Recruit / dismiss | Horn / switch seats |
| Start / Menu | Pause | Pause |

**Menus and map.** Use the D-pad or left stick to navigate, A to confirm and B to go back. In F7, right and left open and close submenus. In the game's menus, move the pointer with the right stick and click with RT or X. On the map, hold RT to drag, use LB / RB to zoom out / in, LT to clear the route and Y to inspect a location. **Back + Start** toggles the port's free pointer. In this mode A clicks and X confirms. Toggle it off to resume camera control.

**Extra controls.** Hold Back and press LB for the next station, RB for the next song, left stick click to toggle the radio or right stick click for Vigilante. Back + LT switches seats and Back + RT uses the special action. Back + D-pad up, right, down and left sends vehicle actions 3 through 6. Back + A, B, X and Y sends actions 7, 8, 9 and 0. Availability depends on the vehicle.

**Fine tuning.** To customize the defaults below, close the game and edit the `[Gamepad]` section of `PB3-F7.ini`. Keep the other sections intact. The sensitivity presets and inversion in F7 update the same file. Dead zones use raw stick units from 0 to 30000. A higher value filters more drift. The trigger threshold accepts 0 to 240. Both speed values accept 50 to 5000. Set `Enabled=0` to disable the integration on the next launch.

```ini
[Gamepad]
Enabled=1
LeftDeadzone=7849
RightDeadzone=8689
TriggerThreshold=30
LookSpeed=960
CursorSpeed=1050
InvertY=0
```

For diagnostics, launch `./"Play with F7.sh" --debug` from the game folder and look for `[PB3] XInput`. If each button acts twice, turn off other controller-to-keyboard mappings for this game. The on-screen key names come from the PC port. Text entry still uses the keyboard.

## In-game camera on 1.3 and 1.4 Beta

Pause the game, select **Photo** and click the camera icon. All F7 profiles save a PNG to the `Photos` folder beside the executable. Filenames use UTC timestamps. The share button also saves a local copy. No photos are uploaded.

The image comes from the in-game camera and preserves the exposure setting. The output is 8-bit RGB per channel. HDR is converted to SDR. If the folder is unwritable or the drive is full, check the terminal message, fix the problem and retry without restarting the game.

## First steps

Press **F7** during local play. Use the mouse or the arrow keys and Enter. Press Esc to close the menu. The first line shows who you control, current and maximum health, time of day and estimated FPS. The second line shows the last action or a hint. Reopen the menu to refresh these readings.

The menu opens in English by default. Choose **Language / Idioma → Português (Brasil)** to switch to Portuguese, or **English** to switch back. The change applies the next time the menu opens. The launchers read your preference at startup.

| Default shortcut | Action |
| --- | --- |
| F7 | Open the menu |
| Ctrl + F8 | Heal on foot or repair your vehicle. Also heal the driver when the game confirms their identity. |
| Ctrl + F9 | Stop horizontal vehicle movement |
| Shift + F7 | Cycle through weather presets |
| Ctrl + F7 | Restore natural weather and time |

Enable **Shortcuts and preferences → Keep F7 open after each action** to make several changes in a row. Press Esc to leave. **Disable all mods** clears pending requests and stops menu effects. The engine may finish an event that has already started, such as a tornado.

## Shortcuts and preferences

Under **Shortcuts and preferences**, choose Ctrl with F1 through F5, F8, F9 or F12. Reopen F7 if needed. Your next selection assigns the action without running it. The header shows which key you are configuring. Choose **Remove this shortcut** to free the key or **Cancel assignment** to keep its current action. The game can still use unassigned keys. Immediate actions require control of an appropriate local player or vehicle when triggered.

All graphics profiles in the same installation share **PB3-F7.ini**. It stores persistent options, language, manual weather and time, and shortcuts. Timed events, escort targets, queued actions and remembered ammo last only for the session. Launching with `--debug` enables diagnostics at startup.

Each category has a reset command. Resetting player or vehicle settings also disables joint protection. To restore all defaults, close the game and rename **PB3-F7.ini**. A new configuration starts with **Infinite coins** enabled.

## Player and weapons

- **God mode on foot and in vehicles** follows you when you switch control. Choosing an individual health, regeneration or vehicle protection mode cancels joint protection. Scripted deaths and map boundaries may still kill the player.
- **Impact protection** blocks recognized collisions on foot. Gunfire and some falls or vehicle impacts can still cause damage.
- **Player** includes instant healing, full health, regeneration, god mode on foot and normal, 1.5× or 2× speed. Animation and physics still affect movement.
- **Equip a weapon** shows the current weapon ID and eleven ammo reserves by ID and capacity. Select one to refill and equip it. Official weapon names are unconfirmed. Special animations may require a manual switch, and missions can restrict selection.
- **Weapons and ammo** lets you give all weapons, refill nonempty reserves, keep ammo full, remove firing cooldowns and enable one-hit kills for recognized projectiles.
- **Continuous ammo** replenishes active reserves and clears two known negative cooldown timers. Some animations and repeat button presses may still be required.
- **Restore weapons on respawn** remembers your ammo on foot. If the mod observes your health reach zero and you return within 45 seconds, it replaces lost ammo while preserving any larger amounts you acquired. Recovery may fail if the game removes control before reporting your death.

## Vehicles

On 1.4 Beta, hold **Space** while steering a road car to drift. The handbrake has its own binding under **Controls → Driving**. Hold **W + S** for a burnout and release **S** to accelerate. The F7 brake command still stops horizontal movement once.

- **Center vehicle camera** is available in local play on 1.3 and 1.4 Beta. After you look around, the camera keeps your viewing angle relative to the vehicle through turns. Aiming stays independent. The camera no longer recenters after three seconds. Choose **F7 → Vehicle → Center vehicle camera** to resume normal follow, or assign the action under **Shortcuts and preferences**.
- **Repair on entry** restores vehicle health once per vehicle change. Instant repair, gradual repair, full health and vehicle god mode remain available. Visible damage may persist.
- Choose **1.5×, 2× or 3× acceleration** and press W or Up. The mod multiplies the speed gained between simulation steps, with a cap per step and a top speed limit. It does not multiply top speed. S or Down suspends the extra acceleration.
- **Super speed** activates while you hold Shift in a moving vehicle. It replaces the acceleration multiplier and preserves vertical velocity. Choose **Stock acceleration** to disable both options.
- **Brake now** zeros horizontal velocity once. Holding the accelerator can get you moving again.
- **Try to flip the vehicle upright** uses an impulse and up to two seconds of physical rotation. It leaves position coordinates alone. Try it in open space at very low speed. This is experimental and may fail if the vehicle is trapped.

## Escort

Approach a target and open **Escort**. Mark the nearest person or your current vehicle. On foot, the vehicle option picks the nearest vehicle. Search ranges are 12 world units for people and 18 for vehicles. The nearest target can be an opponent. The mod does not identify allies or mission objectives.

Protect up to six targets. The mod blocks known damage sources and restores observed health while each game object remains valid. It cannot revive a dead target. Use **End all escorts** to clear the list before a mission requires you to destroy a protected vehicle.

## Weather, time and events

Choose **Weather** for automatic weather, clear skies, clouds, drizzle, rain, thunderstorms, fog or partly cloudy skies. **Start a tornado** requests the native event. The engine chooses terrain and trajectory. If there is no valid terrain, try another location.

**Time of day** provides six presets, a freeze option in 15-minute increments, and adjustments of 15 minutes or one hour. It leaves the mission timer alone. **Timed events** offers six sequences. Time continues while paused. An event restores your manual settings when it ends. Changing weather or time ends the current sequence.

## Coins, saves and recovery

**Infinite coins** uses the game's built-in unlimited mode for local play. The game handles the coin display, price checks and spending. Its timed ad breaks are suspended while the option is active. Manual pauses and mission prompts still work.

Uncheck the option to use your profile's own balance and timer again. F7 keeps your choice in `PB3-F7.ini` under `SaldoReal` (0 for unlimited, 1 for the profile setting). It leaves the saved unlimited flag alone. The override is suspended in online rooms. This setting only affects coins. Cash prices still use campaign cash.

The Linux launchers call **salvar.py** with Python 3 before Wine starts. The private **Backups F7** directory holds the last five distinct states of `game-data/Payback.ini` and the `.sav` files at the top level of `game-data`. Launching an executable directly skips this step. A backup failure prints a terminal warning. To restore a backup, close the game, copy your current progress somewhere safe and extract the chosen archive into the same installation directory.

Launch **Payback 3.exe** to play without F7. All executables in the same installation share saves. Items obtained during a session can remain in the save after you turn off **Infinite coins**. Keep your backups private.

## Diagnostics

Run one command in the game folder.

```bash
./"Play with F7.sh" --debug
./"Play with graphics.sh" --quality --debug
./"Play Realistic.sh" --debug
./"Play Realistic+.sh" --debug
```

Look for `[PB3]` in **PB3-Menu.log**, **PB3-Graficos.log**, **PB3-Realista.log** or **PB3-Realista+.log**. Under **Diagnostics**, print the current state or enable a report every three seconds. The counters record interventions by the mod. Physics or scripts can change the final result.

- `coins=native-unlimited` identifies the local override. `coins=regular` uses the profile setting.
- `turbo_shift` counts steps that detected Shift. `boosts` and `accelerations` count changes applied. The `engine` values mean idle (0), waiting for a key (1), waiting for speed gain (2), boosting (3), at the limit (4) and long pause (5).
- `brakes`, `flips`, `repairs`, `inventories` and `escort` report actions and targets. `no_target` counts unsuccessful searches. `save_failed=1` means the menu could not save preferences.
- `blocks`, `explosions_blocked`, `hits`, `reloads` and `steps` record combat and movement changes.
