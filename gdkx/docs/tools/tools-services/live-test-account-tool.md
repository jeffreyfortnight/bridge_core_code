---
title: "Test Account command-line tool (XblTestAccount.exe)"
description: "Command-line tool to sign in an XBOX test account and manage its privileges and privacy settings in a sandbox."
kindex:
- Test Account command-line tool (XblTestAccount.exe)
- Test Account command-line tool
- XblTestAccount.exe
- XBOX services, Test Account command-line tool
- XBOX services, Test Account command-line tool (XblTestAccount.exe)
- XBOX services, XblTestAccount.exe
- XBOX services, test account privileges
- XBOX services, test account privacy settings
ms.topic: article
ms.localizationpriority: medium
author: zachhooper
ms.author: zachhooper
ms.date: '09/21/2026'
edited: 09/21/2026
permissioned-type: public
---

# Test Account command-line tool (XblTestAccount.exe)

> [!IMPORTANT]
> `XblTestAccount.exe` ships with the **October 2026 GDK** release. Earlier GDK releases don't include it. To manage test account privileges and privacy settings on an earlier release, use the **Privilege** and **Privacy** tabs of the [Test Account tool (XblTestAccountGui.exe)](./live-xbox-live-account-tool.md).

`XblTestAccount.exe` signs an XBOX test account in to a sandbox and caches the credential, so later runs get a user token without showing any UI. It also reads and changes the privileges and privacy settings of the signed in account, which makes it the command-line equivalent of the **Privilege** and **Privacy** tabs in [XblTestAccountGui.exe](./live-xbox-live-account-tool.md).

The tool is most useful for two things:

- **Unattended and scripted testing.** Sign an account in once, then drive privilege and privacy changes from a script or a build step without a UI prompt. A cached credential is also what lets [XblPlayerDataReset.exe](./live-player-data-reset.md) run without prompting for each account.
- **Reproducing restricted-account scenarios.** Block a privilege such as **254 (Multiplayer Sessions)** or set a privacy setting to `Blocked`, then confirm that your title handles the resulting [XUserCheckPrivilege](../../reference/system/xuser/functions/xusercheckprivilege.md) failure correctly.

This command-line tool is part of the Microsoft Game Development Kit (GDK) and `XboxLiveTools.zip`. For more information, see [Development tools for XBOX services](./live-tools.md).

## Usage

`XblTestAccount.exe <command> [options]`

| Command | Description |
| ------- | ----------- |
| [signin](#signin) | Sign a test account in to a sandbox and cache the credential |
| [signout](#signout) | Sign the current test account out and clear its cached tokens |
| [show](#show) | Show the signed in test account |
| [privilege show](#privilege-show) | List privileges and the state the account holds each one in |
| [privilege block, privilege allow](#privilege-block-and-privilege-allow) | Restrict or unrestrict a privilege on the account |
| [privacy show](#privacy-show) | List every privacy setting with its current value |
| [privacy set](#privacy-set) | Change one privacy setting on the account |

| Option | Description |
| --- | --- |
| `--help`, `-h`, `-?`, `/?` | Display the help screen. Works on any command, for example `XblTestAccount.exe privilege show --help`. |
| `--version` | Display version information. Root-level flag, for example `XblTestAccount.exe --version`. |

Every command except `signin` and `signout` acts on the account that `signin` cached, and works against the sandbox that account signed in to. There's no per-command sandbox option, because the privilege and privacy services are keyed by XUID rather than by sandbox. To work against a different sandbox, run `signin` again for that sandbox.

Commands return `0` on success and `-1` on failure. A failure prints its reason to `stderr`, so a script can separate diagnostics from the output it parses.

Use `-j` (`--json`) on any of the `show` commands to get parsable JSON instead of a table.

## signin

`XblTestAccount.exe signin -u <testaccountemail> -s <sandboxid> [-f]`

Signs a test account in and caches the credential. Sign-in UI appears only when there's no usable cached credential, or when you pass `--force`.

| Option | Description |
| --- | --- |
| `-u`, `--name` | Required. The user name (email address) of the test account. |
| `-s`, `--sandbox` | Required. The sandbox to sign the test account in to. |
| `-f`, `--force` | Optional. Ignore any cached credential and always show the sign-in UI. |

The account must have access to the sandbox you name, otherwise sign-in fails. For information about creating accounts and granting sandbox access, see [Creating test accounts](../../services/develop/test-accounts/live-setup-testaccounts.md).

### signin example

```console
> XblTestAccount.exe signin -u xdks-testaccount00000@xboxtest.com -s XDKS.1
Test account xdks-testaccount00000@xboxtest.com has successfully signed in to sandbox XDKS.1.
    Gamertag : Player2Ab3Cd4Ef
    XUID : 2814662587742527
    Sandbox : XDKS.1
    Age Group : Adult

Run "XblTestAccount privilege show" for its privileges, or "XblTestAccount privacy show" for its privacy settings.
```

## signout

`XblTestAccount.exe signout`

Deletes the cached test account information and clears the cached test account tokens. Reports an error when no account is signed in.

### signout example

```console
> XblTestAccount.exe signout
Test account xdks-testaccount00000@xboxtest.com has successfully signed out.
```

## show

`XblTestAccount.exe show [-j]`

Reports which test account is currently signed in. Privileges and privacy settings have their own commands, so this command reports identity only.

| Option | Description |
| --- | --- |
| `-j`, `--json` | Optional. Write the output as parsable JSON instead of a table. |

### show example

```console
> XblTestAccount.exe show
Test account xdks-testaccount00000@xboxtest.com is currently signed in.
    Gamertag : Player2Ab3Cd4Ef
    XUID : 2814662587742527
    Sandbox : XDKS.1
    Age Group : Adult
```

### show JSON output

```json
{
  "userName": "xdks-testaccount00000@xboxtest.com",
  "gamertag": "Player2Ab3Cd4Ef",
  "xuid": "2814662587742527",
  "sandbox": "XDKS.1",
  "ageGroup": "Adult"
}
```

## privilege show

`XblTestAccount.exe privilege show [-r] [-b] [-j]`

Lists every privilege the tool knows about together with the state the signed in account holds it in, so one listing covers both the names and the states.

| Option | Description |
| --- | --- |
| `-r`, `--refresh` | Optional. Mint a new token so that privileges are reported as they are now, rather than as they were at sign-in. |
| `-b`, `--blocked` | Optional. Report only the privileges that are restricted. |
| `-j`, `--json` | Optional. Write the output as parsable JSON instead of a table. |

Privileges are claims on the user token, so without `--refresh` the command reports them as they were when the account signed in. Pass `--refresh` after any change, whether that change came from this tool or from somewhere else.

Each privilege is reported in one of three states.

| State | Meaning |
| --- | --- |
| `Granted` | The token carries the privilege. |
| `Restricted` | The token carries the privilege as restricted. |
| `Not held` | The token names the privilege in neither claim, so the account simply doesn't have it. |

The note at the end of each row says where the privilege is controlled from: `(editable)` means this tool can change it directly, and `(set with: privacy set <setting>)` means the service derives it from a privacy setting. A privilege with no note is fixed by the service, for a reason such as the age group of the account. A privilege number that the tool has no name for is listed as `(unknown)`, because the service mints new numbers from time to time.

### privilege show example

```console
> XblTestAccount.exe privilege show --refresh
Privileges for Player2Ab3Cd4Ef (2814662587742527):
    185  Cross Network Play                        Granted     (editable)
    189  Non-interactive Sessions                  Restricted
    234  Video Communications (People On My List)  Granted     (set with: privacy set CommunicateUsingVideo)
    247  User Generated Content                    Granted     (set with: privacy set AllowUserCreatedContentViewing)
    252  Comms (text and voice)                    Restricted  (set with: privacy set CommunicateUsingTextAndVoice)
    254  Multiplayer Sessions                      Restricted  (editable)
    ...
```

To list only what's currently restricted, add `-b`.

```console
> XblTestAccount.exe privilege show --refresh -b
Restricted privileges for Player2Ab3Cd4Ef (2814662587742527):
    189  Non-interactive Sessions  Restricted
    252  Comms (text and voice)    Restricted  (set with: privacy set CommunicateUsingTextAndVoice)
    254  Multiplayer Sessions      Restricted  (editable)
```

### privilege show JSON output

```json
[
  {
    "id": 254,
    "name": "Multiplayer Sessions",
    "state": "Restricted",
    "editable": true,
    "privacySetting": null
  },
  {
    "id": 252,
    "name": "Comms (text and voice)",
    "state": "Restricted",
    "editable": false,
    "privacySetting": "CommunicateUsingTextAndVoice"
  }
]
```

`name` is `null` for a privilege number the tool has no name for.

## privilege block and privilege allow

`XblTestAccount.exe privilege block <privilegenumber> [<privilegenumber> ...]`  
`XblTestAccount.exe privilege allow <privilegenumber> [<privilegenumber> ...]`

Restricts or unrestricts one or more privileges on the signed in account. Pass privilege numbers, which you can read from [privilege show](#privilege-show).

Only two privileges can be restricted this way, matching what `XblTestAccountGui.exe` exposes:

| Privilege | Name |
| --- | --- |
| 185 | Cross Network Play |
| 254 | Multiplayer Sessions |

The tool rejects any other number up front, rather than letting the service reject it with a bare HTTP 400 that carries no explanation. Where the number you passed is one the service derives from a privacy setting, the error names the `privacy set` command to run instead.

Privileges that the service derives from a privacy setting are changed through that setting:

| Privilege | Controlled by |
| --- | --- |
| 234 (Video Communications (People On My List)) | `privacy set CommunicateUsingVideo` |
| 247 (User Generated Content) | `privacy set AllowUserCreatedContentViewing` |
| 251 (Comms (People On My List)) | `privacy set CommunicateUsingTextAndVoice` |
| 252 (Comms (text and voice)) | `privacy set CommunicateUsingTextAndVoice` |

Some privileges are derived from another privilege. For example, the service restricts **189 (Non-interactive Sessions)** by itself when **254 (Multiplayer Sessions)** is restricted.

`block` and `allow` confirm the change and stop there rather than printing a list, because the list would come from the parental service and so would disagree with `privilege show`: a privilege the service derives from a privacy setting is enforced through the token claims and never appears in the parental list. Use `privilege show --refresh -b` to read the effective set.

### privilege block example

```console
> XblTestAccount.exe privilege block 254
Restricting 254 (Multiplayer Sessions) on Player2Ab3Cd4Ef (2814662587742527).
Done. Run "XblTestAccount privilege show --refresh -b" for the privileges now restricted.
```

### privilege allow example

```console
> XblTestAccount.exe privilege allow 185 254
Unrestricting 185 (Cross Network Play), 254 (Multiplayer Sessions) on Player2Ab3Cd4Ef (2814662587742527).
Done. Run "XblTestAccount privilege show --refresh -b" for the privileges now restricted.
```

## privacy show

`XblTestAccount.exe privacy show [-j]`

Reports every privacy setting the service exposes on the account, with its current value. This is also how you discover the setting names that [privacy set](#privacy-set) accepts, because the service is the only authority on which settings exist.

| Option | Description |
| --- | --- |
| `-j`, `--json` | Optional. Write the output as parsable JSON instead of a table. |

A setting that controls a privilege is annotated with that privilege number.

### privacy show example

```console
> XblTestAccount.exe privacy show
Privacy settings for Player2Ab3Cd4Ef (2814662587742527):
    AllowUserCreatedContentViewing     Everyone        (controls privilege 247)
    CommunicateDuringCrossNetworkPlay  Everyone
    CommunicateUsingTextAndVoice       Blocked         (controls privilege 252)
    CommunicateUsingVideo              PeopleOnMyList  (controls privilege 234)
    ShareFriendList                    Everyone
    ...
```

### privacy show JSON output

```json
[
  {
    "setting": "AllowUserCreatedContentViewing",
    "value": "Everyone",
    "privilege": 247
  },
  {
    "setting": "CommunicateDuringCrossNetworkPlay",
    "value": "Everyone",
    "privilege": null
  }
]
```

## privacy set

`XblTestAccount.exe privacy set <setting> <value>`

Changes one privacy setting on the signed in account.

| Argument | Description |
| --- | --- |
| `setting` | Required. The setting name, for example `CommunicateUsingTextAndVoice`. Matched without regard to case against the settings the service reports. |
| `value` | Required. One of `Everyone`, `PeopleOnMyList`, or `Blocked`. |

The tool also accepts a few shorthand values.

| You type | Value applied |
| --- | --- |
| `all` | `Everyone` |
| `friends`, `friendsonly`, `people` | `PeopleOnMyList` |
| `block` | `Blocked` |

Quote a setting name or value that contains a space. When the name you pass isn't a setting the service exposes, the error lists the settings that are available on the account.

Where the setting controls a privilege, the tool names that privilege so you know what to re-read.

### privacy set example

```console
> XblTestAccount.exe privacy set CommunicateUsingTextAndVoice Blocked
Setting CommunicateUsingTextAndVoice to Blocked on Player2Ab3Cd4Ef (2814662587742527).
CommunicateUsingTextAndVoice is now Blocked.
This setting controls privilege 252 (Comms (text and voice)). Run "XblTestAccount privilege show --refresh" to see it take effect.
```

## Remarks

**A privacy setting and a privilege aren't the same thing.** A privacy setting is the account's own choice about who it shares with. A privilege is a restriction the parental service applies. Some privileges are derived from a privacy setting, which is why changing the setting is the only way to move them.

**Any value other than `Everyone` restricts.** For a privilege derived from a privacy setting, `PeopleOnMyList` restricts the privilege just as `Blocked` does.

**Changes take a moment to become visible.** A privacy write isn't immediately visible to a read, so the tool reads the value back until the change appears and warns you if it never does. Token claims settle a little after a privilege change too, so a `privilege show --refresh` issued straight afterward might still report the old value. Repeat it after a moment.

**Signing in once enables unattended runs.** Other tools that sign test accounts in, such as [XblPlayerDataReset.exe](./live-player-data-reset.md), only show sign-in UI for an account that has no cached credential. Running `XblTestAccount.exe signin` once per account beforehand lets those runs go through unattended.

**This tool uses a user credential, not a developer credential.** The privilege and privacy endpoints need a user token for the test account, so [XblDevAccount.exe](./live-dev-account-tool.md) sign-in doesn't substitute for it. Conversely, this tool doesn't replace `XblDevAccount.exe` for tools that need a Partner Center credential.

**Restricting a privilege can invalidate an outstanding token.** The tool handles this by minting a fresh token and retrying once, so a change followed immediately by a read succeeds rather than failing with HTTP 401.

**Switching the sandbox your PC runs in is a separate step.** `signin` chooses the sandbox this tool authenticates against. It doesn't change the sandbox your development PC is in. For that, see [PC Sandbox Switcher (XblPCSandbox.exe)](./live-pc-sandbox-switcher.md).

## Reference API documentation

- [XUserCheckPrivilege](../../reference/system/xuser/functions/xusercheckprivilege.md)
- [XUserPrivilege](../../reference/system/xuser/enums/xuserprivilege.md)

## See also

- [Development tools for XBOX services](./live-tools.md)
- [Test Account tool (XblTestAccountGui.exe)](./live-xbox-live-account-tool.md)
- [Developer Account tool (XblDevAccount.exe)](./live-dev-account-tool.md)
- [Player Data Reset tool (XblPlayerDataReset.exe)](./live-player-data-reset.md)
- [PC Sandbox Switcher (XblPCSandbox.exe)](./live-pc-sandbox-switcher.md)
- [Creating test accounts](../../services/develop/test-accounts/live-setup-testaccounts.md)


