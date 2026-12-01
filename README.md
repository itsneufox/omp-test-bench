# neufox's OMP Test Bench

[![CI](../../actions/workflows/ci.yml/badge.svg)](../../actions/workflows/ci.yml)

A community-built **open.mp** server. Anyone can add features by pull request, and CI compiles and tests every change, so broken scripts never get merged.

It started as [neufox's Base Script](#credits): accounts, admins and commands, with the code organised so each feature lives in its own folder. Want to add something? Read [CONTRIBUTING.md](CONTRIBUTING.md).

### Download and run

Download **`neufoxs-omp-test-bench.zip`** from the [latest release](../../releases/latest). It's ready to run: the gamemode is already compiled and `mysql.ini` is already set up for a default local MySQL. A new release is published automatically every time a change passes all checks.

1. Start MySQL and create a database called `basescript` ([Step 1 and 2](#1-quick-start)).
2. Start `omp-server.exe` (Windows) or `./omp-server` (Linux).
3. Connect to `127.0.0.1:7777`. The first account registered becomes the owner.

Working on the code instead? Clone the repo and follow the [Quick start](#1-quick-start).

**What you get:**

- **A playground**: every open.mp NPC native as a command (`/npchelp`), test vehicles, objects and actors (`/worldhelp`), a self-test (`/runautotest`) and trains driven by NPCs around San Andreas
- **The shell game**: eight tables at Grove Street (`/table0`, `/shell`), betting your real account money

- **Accounts**: players register and log in, passwords are stored safely (bcrypt), and progress is saved in MySQL
- **Admins**: 3 levels; the first person to register becomes the owner
- **Commands**: `/help`, `/pm`, `/v`, `/kick`, `/ban` and more
- **Safety**: the server locks itself while starting, or if the database goes down, so players never join a broken server
- **Autosave**: every 5 minutes, when players leave, and when the server stops
- **Tidy code**: every feature lives in its own folder, with comments written for beginners

Everything is included for **Windows and Linux**: the server, the compiler and all plugins.

---

## Contents

1. [Quick start](#1-quick-start)
2. [Your first changes](#2-your-first-changes)
3. [How the code is organised](#3-how-the-code-is-organised)
4. [The four ideas you need](#4-the-four-ideas-you-need)
5. [Making your own module](#5-making-your-own-module)
6. [Commands](#6-commands)
7. [Common mistakes](#7-common-mistakes)
8. [Troubleshooting](#8-troubleshooting)
9. [Words you'll see](#9-words-youll-see)
10. [Testing](#10-testing)
11. [What's included](#11-whats-included)

---

## 1. Quick start

### Step 1: Install MySQL

The server stores accounts in a MySQL database, so you need a MySQL server running on your PC.

- **Windows**: install [XAMPP](https://www.apachefriends.org/), open the XAMPP Control Panel and click **Start** next to **MySQL**.
- **Linux**: install `mariadb-server` (or `mysql-server`) with your package manager and start it.

### Step 2: Create the database

Create an empty database called `basescript`.

- **XAMPP**: click **Admin** next to MySQL (this opens phpMyAdmin), click **New**, type `basescript`, click **Create**.
- **Command line**: run `CREATE DATABASE basescript;`

You don't need to create any tables. The server does that itself.

### Step 3: Tell the server how to log in to MySQL

Make a copy of `mysql.ini.example` and name it `mysql.ini` (the release zip already has one). Open it and check the details:

```ini
hostname = 127.0.0.1
username = root
password =
database = basescript
server_port = 3306
```

With a fresh XAMPP these defaults already work (user `root`, no password).

> `mysql.ini` is listed in `.gitignore`, so your database password never gets uploaded to GitHub.

### Step 4: Compile the gamemode

(Skip this if you downloaded the release zip, it's already compiled.)

"Compiling" turns the code you write (`.pwn` / `.inc` files) into a file the server can run (`.amx`).

- **Windows**: double-click `build.bat`.
- **Linux**: run `./build.sh`.
- **VS Code** (either system): open this folder and press `Ctrl+Shift+B`.

When it works you'll see a size summary and **no errors**, and the file `gamemodes/basescript.amx` appears.

### Step 5: Start the server

- **Windows**: double-click `omp-server.exe`.
- **Linux**: run `./omp-server`.

Watch the console. A good start looks like this:

```
[SERVER] Locked: Starting
[DATABASE] Connected to MySQL.
[SERVER] Unlocked.
[SERVER] Startup complete, players can join.
```

### Step 6: Join

Open SA-MP or the open.mp launcher, connect to `127.0.0.1:7777`, choose a password and you're in.

**The first account ever registered becomes the owner.** Type `/acmds` to see what you can do.

---

## 2. Your first changes

Get comfortable with some small changes. After each one: **compile, restart the server, test**.

### Change the starting money

Open `gamemodes/source/server/misc/constants.inc` and find:

```pawn
#define STARTING_MONEY              (5000)
```

Change `5000` to anything you like. New accounts will start with that much.

> Most simple settings (server name, colours, password rules, admin levels) are in that same file.

### Change the server name

The name in the server browser comes from `"name"` in `config.json`. The name used inside the script (welcome message and so on) is `SERVER_NAME` in `constants.inc`. Change both.

### Add a command

Open `gamemodes/source/player/commands/player_commands.inc` and add this at the bottom:

```pawn
CMD:hello(playerid, params[])
{
    SendInfoMessage(playerid, "Hello, %s! You have $%d.", ReturnPlayerName(playerid), Player_GetMoney(playerid));
    return 1;
}
```

Compile, restart, and type `/hello` in game.

### Add a spawn point

Go somewhere in game and type `/pos`. Copy the numbers it prints into `Spawn_Points` in `gamemodes/source/player/spawns/api.inc`:

```pawn
{ 1642.0815, -2335.2656, 13.5469, 0.0 }, // My new spawn
```

### Add a skin to class selection

Before spawning, players pick a skin in GTA's class selection (it's shown behind the login dialog, and they press **Spawn** after logging in). The skins are listed in `Spawn_Classes` in `gamemodes/source/player/spawns/api.inc`. Add a line with a skin ID (0-311, except 74):

```pawn
    170, // Worker
    287  // Army (my new class)
```

Compile and restart. The skin they pick is saved to their account.

---

## 3. How the code is organised

```
gamemodes/
├── basescript.pwn              <- the file you compile (it only loads source/entry)
└── source/
    ├── entry.inc               <- THE LIST of every module, in load order
    ├── dependencies/           <- libraries made by other people (don't edit)
    ├── _template/              <- an example module to copy for your own features
    ├── server/                 <- systems for the whole server
    │   ├── misc/               settings, colours, message helpers
    │   ├── operation/          locks the server while it starts or is broken
    │   ├── database/           MySQL connection
    │   ├── clock/              in-game time
    │   ├── vehicles/           personal vehicles (/v)
    │   ├── world/              playground: test vehicles, object, actor, /cleanup
    │   ├── npcs/               playground: every NPC native as a command
    │   ├── shellgame/          the shell game tables, betting account money
    │   └── autotest/           NPC/vehicle/object/actor self-test (/runautotest)
    └── player/                 <- systems for each player
        ├── variables/          everything we know about a player
        ├── accounts/           register, login, saving
        ├── spawns/             class selection and where players appear
        └── commands/           the general /commands and the login check
filterscripts/
└── npc_trains.pwn              five trains driven by NPCs (loaded by config.json)
npcmodes/recordings/            the recordings the trains (and /startplayback) play
```

**A module** is one folder = one feature. Every module has the same files:

| File        | What's inside |
|-------------|---------------|
| `main.inc`  | The module's **hooks**: what it does when something happens (a player connects, dies, ...). |
| `api.inc`   | The module's **functions**: what other modules can ask it to do (`Player_GetMoney`, `Clock_SetTime`, ...). |
| `enum.inc`  | Lists of fields, if the module needs one. |
| `README.md` | What the module does and which functions it has. **Read these!** |
| `tests.inc` | The module's **tests**, run by CI on every pull request. Required for new modules (see [CONTRIBUTING.md](CONTRIBUTING.md#writing-tests-testsinc)). |

To find where something happens, open `entry.inc`, find the module's name and open its folder.

---

## 4. The four ideas you need

### Idea 1: Hooks (many modules, one callback)

In plain Pawn, `OnPlayerConnect` can only be written **once**. Here, every module can have its own, by writing `hook` in front:

```pawn
hook OnPlayerConnect(playerid)
{
    SendClientMessage(playerid, -1, "Hello from my module!");
    return 0;
}
```

The rules:

- **Always `return 0;`** at the end of a hook. Returning anything else **stops** the same callback in every module after yours.
- Hooks run in the order modules are listed in `entry.inc`.
- A file can only hook each callback **once**. Put a second one in another file.
- A file with hooks needs `#include <pp_hooks>` above its first hook (every `main.inc` already has it).

Two extra callbacks you can hook:

| Callback | When it runs |
|----------|--------------|
| `hook OnPlayerLogin(playerid, bool:is_new_account)` | A player just logged in or registered. Load your module's data here. |
| `hook OnServerReady()` | Startup has finished and players can join. |

### Idea 2: Getters and setters (don't touch other modules' data)

Each module keeps its data private (`static`). To read or change it, you call the module's functions:

```pawn
new money = Player_GetMoney(playerid);   // getter: read a value
Player_SetMoney(playerid, 1000);         // setter: change a value
Player_GiveMoney(playerid, -50);         // take $50 away
```

Why bother? Because setters can do extra work for you. `Player_SetMoney` also updates the money on the player's screen, so it can never get out of sync. And the money lives on the server, so a cheater can't edit it.

> Use `Player_GetMoney`, **not** `GetPlayerMoney`. `GetPlayerMoney` asks the player's game, which a cheater controls.

The full list is in [`player/variables/README.md`](gamemodes/source/player/variables/README.md).

### Idea 3: Waiting for things (PawnPlus)

Some things take time: the player typing in a dialog, MySQL answering, checking a password. Normally you'd split that code across several callbacks. With **PawnPlus** you just wait, on one line:

```pawn
new Cache:result = Database_Query(query);    // waits for MySQL
```

```pawn
new response[DIALOG_RESPONSE];
task_await_arr(ShowAsyncDialog(playerid, DIALOG_STYLE_INPUT, "Name", "Type a name:", "OK", "Cancel"), response);

if (response[DIALOG_RESPONSE_RESPONSE])           // they clicked OK
{
    SendInfoMessage(playerid, "You typed: %s", response[DIALOG_RESPONSE_INPUTTEXT]);
}
```

**The server does not freeze while it waits.** Only your function pauses, and it carries on when the answer arrives. You never need dialog IDs or `OnDialogResponse`.

Three rules for code that waits:

1. **Run it with `pawn_call_public`.** Put the waiting code in a `public` function and start it like this:
   ```pawn
   forward MyModule_AskName(playerid);
   public MyModule_AskName(playerid)
   {
       // ... waiting code ...
   }

   CMD:name(playerid, params[])
   {
       pawn_call_public("MyModule_AskName", "d", playerid);
       return 1;
   }
   ```
   That gives it its own "thread": it can pause without pausing the command or hook that started it. `/changepassword` and the template module work this way.
2. **After waiting, check the player is still there.** They might have left while you waited. Use `Player_IsLoggedIn(playerid)`, and to be really sure, check their account ID is still the same (see `_template/api.inc`).
3. **Always `cache_delete(result)`** when you're done with a `Database_Query` result.

### Idea 4: The database

Two functions do almost everything:

```pawn
// Need something back? Database_Query waits for the answer.
new query[128];
mysql_format(Database_GetHandle(), query, sizeof(query),
    "SELECT `money` FROM `accounts` WHERE `name` = '%e'", name);

new Cache:result = Database_Query(query);
if (result == MYSQL_INVALID_CACHE) return 0;   // the query failed

new money;
if (cache_num_rows() > 0) cache_get_value_name_int(0, "money", money);
cache_delete(result);
```

```pawn
// Just saving? Database_Execute sends it and moves on.
mysql_format(Database_GetHandle(), query, sizeof(query),
    "UPDATE `accounts` SET `money` = %d WHERE `id` = %d", money, account_id);
Database_Execute(query);
```

In `mysql_format`, **always use `%e` for text** (names, messages, anything a player typed). It makes the text safe. Using `%s` lets players break or delete your database (this is called "SQL injection").

---

## 5. Making your own module

Don't start from nothing: copy [`gamemodes/source/_template/`](gamemodes/source/_template/README.md). It's a complete small module (a "coins" balance with its own table, loading, saving, and a player and an admin command) with a comment on every part.

1. Copy `_template` to `gamemodes/source/server/coins/`.
2. In the new `main.inc`, change `#include "source/_template/api"` to `#include "source/server/coins/api"`.
3. In `entry.inc`, add `#include "source/server/coins/main"` under **Server systems**.
4. Compile, restart, type `/coins`.
5. Rename things and make it do what you want.

---

## 6. Commands

| Who | Commands |
|-----|----------|
| **Everyone** | `/help`, `/stats`, `/pm`, `/time`, `/kill`, `/skin`, `/pos`, `/changepassword`, `/v`, `/myvehicles`, `/dv` |
| **Everyone: playground** | `/npchelp` (about 150 NPC commands: `/createnpc`, `/aim`, `/npcmove`, `/setweapon`, `/checkhealth`...), `/worldhelp`, `/spawnvehicles`, `/createobject`, `/createactor`, `/playgroundstatus`, `/cleanup` |
| **Everyone: shell game** | `/table [0-7]`, `/table0` ... `/table7`, `/shell`, `/left`, `/centre` (`/center`), `/right`, `/shellstop`, `/shellstatus`, `/togglelog` |
| **Moderator (1)** | `/acmds`, `/goto`, `/gethere`, `/heal`, `/kick`, `/announce`, `/npcloadrecord`, `/npcunloadrecord`, `/npcunloadallrecords`, `/npcopennode`, `/npcclosenode`, `/npcsetnodepoint`, `/claimnpc` on any NPC |
| **Admin (2)** | `/ban`, `/givemoney`, `/setmoney`, `/settime`, `/runautotest` |
| **Owner (3)** | `/setadmin`, `/lockserver`, `/unlockserver` |

A command looks like this:

```pawn
CMD:give(playerid, params[])
{
    new targetid, amount;
    if (sscanf(params, "ui", targetid, amount))      // "u" = a player, "i" = a number
    {
        return SendUsageMessage(playerid, "/give [player] [amount]");
    }
    // ... do the thing ...
    return 1;
}
```

- **Admin-only?** Put `flags:give(ADMIN_LEVEL_ADMIN)` on the line above `CMD:give`.
- **Another name for it?** Put `alias:give("pay")` on the line below the command.
- Players must be logged in to use any command. That check happens automatically in `player/commands/gate.inc`.

---

## 7. Common mistakes

| Mistake | What happens | Fix |
|---------|--------------|-----|
| A hook ends with `return 1;` | Other modules stop receiving that callback; things break in strange places | Hooks `return 0;` |
| Two `hook OnPlayerConnect` in one file | `error 021: symbol already defined` | Merge them, or move one to another file |
| Forgot `cache_delete(result)` | Memory slowly fills up | Delete every `Database_Query` result |
| `%s` with player text in `mysql_format` | Players can break your database | Use `%e` |
| Waiting code called directly from a hook or command | The hook or command pauses too | Start it with `pawn_call_public` |
| Using the player after waiting without checking | Data goes to the wrong player, or nobody | Check `Player_IsLoggedIn` after every wait |
| `GetPlayerMoney` / `GivePlayerMoney` | Money can be faked or gets out of sync | `Player_GetMoney` / `Player_GiveMoney` |
| `DestroyVehicle` on a `/v` vehicle | The vehicles module still thinks it exists | `Vehicle_Destroy` |
| Edited the code but nothing changed | The server is running the old `.amx` | Compile, then **restart** the server |
| Added a module but it does nothing | It isn't in the list | Add its `#include` to `entry.inc` |

---

## 8. Troubleshooting

**`[SERVER] Locked: Database offline`**
The server couldn't log in to MySQL. Check that MySQL is running (XAMPP: is it green?), that `mysql.ini` exists (not just `mysql.ini.example`), and that the details in it are right. The exact reason is in `logs/plugins/mysql.log`. Fix it and restart the server.

**`[SERVER] Locked: Startup timeout`**
MySQL connected but something took longer than 30 seconds. Look at the console above that line for a `[DATABASE] Query failed` message.

**The server asks for a password when I join**
It's locked; read the console to see why. An owner can also lock it in game with `/lockserver` (`/unlockserver` to undo).

**`Unknown command` for an admin command**
Your admin level is too low. The owner can set it with `/setadmin [player] [level]`.

**`fatal error 100: cannot read from file`**
An `#include` path is wrong. Paths start from the `gamemodes` folder, like `"source/server/coins/main"`, with no `.inc` at the end.

**Errors mentioning a line in a file you didn't change**
Usually a missing `}` or `;` in the file just *before* it in `entry.inc`, or in your own last change.

**`[debug] Run time error` or `[debug] AMX backtrace` in the console**
crashdetect caught a bug and is showing you **the file and line** where it happened. Common causes: an array index out of range (often an invalid `playerid`), or dividing by zero.

**Linux: `permission denied`**
Run `chmod +x omp-server build.sh qawno/pawncc` once.

---

## 9. Words you'll see

| Word | Meaning |
|------|---------|
| **Callback** | A function the server calls when something happens, like `OnPlayerConnect`. |
| **Hook** | Your module's own copy of a callback. All hooks for a callback run, one after another. |
| **`stock`** | A normal function. If nothing uses it, it's left out of the compiled file. |
| **`public`** | A function the server or plugins can call by name (callbacks, timers, `pawn_call_public`). Needs a `forward` line first. |
| **`static`** | Only visible inside the file it's written in. Used to keep a module's data private. |
| **`enum`** | A list of named fields, like the columns of a table. |
| **Tag** (`Float:`, `bool:`, `Cache:`) | A label saying what kind of value something is. The compiler warns if you mix them up. |
| **Task** | PawnPlus: a "promise" of a result that arrives later. `task_await` waits for it. |
| **List** | PawnPlus: an array that grows and shrinks by itself (see the vehicles module). |
| **Cache** | MySQL: the result of a query. Read it with `cache_get_value_...`, then `cache_delete` it. |
| **Getter / setter** | `Thing_GetX` reads a value, `Thing_SetX` changes it. |
| **API** | The functions a module offers to the others (its `api.inc`). |

---

## 10. Testing

Every pull request is checked automatically by GitHub Actions; see
[CONTRIBUTING.md](CONTRIBUTING.md#what-ci-checks) for what runs and how to run
the same checks yourself. In short:

```sh
python3 tests/lint.py      # repo rules: modules listed, README + tests.inc present
python3 tests/run.py       # compile (warnings = errors) + runtime tests + module tests
python3 tests/run.py --smoke
python3 tests/sql.py       # needs mariadb-install-db and mariadbd
```

Add `--qemu` to `run.py` if the host can't run the bundled 32-bit Linux
binaries directly. See [TESTING.md](TESTING.md) for what the core tests cover.

## 11. What's included

| Part | Version | Files |
|------|---------|-------|
| open.mp server | 1.6.7 | `omp-server`, `omp-server.exe`, `components/` |
| Pawn compiler and open.mp includes | 3.10.11 | `qawno/` |
| [PawnPlus](https://github.com/IS4Code/PawnPlus) | 1.5.3 | `plugins/` |
| [MySQL](https://github.com/pBlueG/SA-MP-MySQL) | R41-4 | `plugins/`, `log-core`, `libmariadb.dll` |
| [samp-bcrypt](https://github.com/Sreyas-Sreelal/samp-bcrypt) | 0.4.1 | `plugins/` |
| [crashdetect](https://github.com/AmyrAhmady/samp-plugin-crashdetect) | 4.22 | `plugins/` |
| [sscanf](https://github.com/Y-Less/sscanf) | 2.13.8 | `components/` |
| [Pawn.CMD](https://github.com/katursis/Pawn.CMD) | 3.4.0-omp | `components/` |
| [Streamer](https://github.com/samp-incognito/samp-streamer-plugin) | 2.9.6 | `plugins/`, `gamemodes/source/dependencies/streamer.inc` |
| [neufox's shell game](https://github.com/itsneufox/neufox-s-shell-game) | | `gamemodes/source/dependencies/shellgame.inc` |
| pp_hooks, tdialogs, y_unique | | `gamemodes/source/dependencies/` |

NPCs take player slots: `max_bots` in `config.json` (20) is how many there can be at once. The trains use 5.

Two small fixes were made to the bundled libraries: `pp_hooks` no longer makes crashdetect complain at startup, and `tdialogs` no longer breaks when a player types `%` in a dialog.

## Credits

Made by itsneufox and [the contributors](../../graphs/contributors). Based on neufox's Base Script. The module layout comes from LongWayDrivers.

## License

The server's own code (`gamemodes/`, `tests/`, the docs and CI) is licensed under the [GNU GPL v3.0](LICENSE). By contributing, you agree your contribution is licensed the same way. The bundled open.mp server, compiler, components, plugins and libraries in `gamemodes/source/dependencies/` belong to their authors and keep their own licenses (see [What's included](#11-whats-included)).
