---
title: "Game Security Concepts"
description: "Overview of game security concepts, potential attacks, and helping mitigate attacks."
kindex:
- security
- encryption, authentication
ms.topic: article
ms.localizationpriority: high
author: M-Stahl
ms.author: fschober
edited: 07/12/2021
ms.date: '08/01/2022'
permissioned-type: private
---

# Game Security Concepts

> [!NOTE]
> These best practices are provided as exemplary references and we do not guarantee or warrant that these will be sufficient to achieve your networking security goals, now or in the future. Make sure to assess your implementations independently.

To help protect user information, title integrity, and the Xbox ecosystem, developers are strongly encouraged to design games with security in mind. Security best practices for applications like the [Microsoft Security Development Lifecycle](https://www.microsoft.com/en-us/securityengineering/sdl/) (SDL) should always be considered for game development. These guidelines and best practices provide protections against the most common attacks and design flaws. This results in more stable applications, better protection of user data and as a result, increases user trust in applications and services.
In addition, there are security aspects that are unique for games and gaming ecosystem, especially multiplayer games. These aspects extend a standard security definition and can be grouped as follows:

### Cheating Attacks

Cheating can be defined as any action that allows a player to break rules and often ruin the experience of other players. Extensive cheating in a game can lead players to avoid public matches, or cause game engagement to drop overall.
Specific examples of cheating are:

 * Invincible in-game player character
 * Unlimited weapon ammunition
 * Higher weapon fire rate/action rate
 * Visibility of hidden areas 
 * Automatic in-game/statistic progression through bots or altered game messages
 
 
The simplest reason for the ability of a player to cheat could be unintended effects of game logic or a code bug. Cheaters increasingly attempt to modify game communication instead, either altering, dropping, or duplicating game or service messages. 

To help protect against these attacks, games are encouraged to:

 * Authenticate all network communication
 * Protect all communication channels
 * Verify message integrity and message limits
 * Protect game integrity through use of dedicated servers
 
 
Protection and verification of all game communication, regardless of traffic can greatly reduce and often eliminate cheating that arises from attacks on game communication. 

### Griefing Attacks

Griefing attacks are attacks on the player that do not intend to give the bad actor an advantage, but instead ruin the experience of the target. Griefing can be targeted at specific, often popular, players or at entire game teams or groups. 
Specific examples of griefing are:

 * Insertion of noise/offensive content into in-game voice/text chat
 * Forced disconnection from games (remote or local)
 * Player impersonation
 * Offensive in-game user-generated content
 
 
While attacks can be limited to the play experience within a game some can also extend beyond a game to communities and personal information.

Xbox players can report bad behavior which may in some cases lead to enforcement actions against the offending party. The same functionality is available on some other platforms. However, games cannot rely on reporting only and are encouraged to help protect their players through:

 * Authentication of all network communication
 * Protection of all communication channels
 * Avoiding storing/sending non-essential player information
 * Encryption and limiting access to stored player information
 * Altering game design to limit impact of in-game griefing
 * Monitoring of user-generated content
 

Protection against griefing attacks strongly depends on the game and game features. Games with larger social components (e.g. MMOs) can have drastically different attack possibilities than 1:1 casual multiplayer games. 

### Device Attacks

Device attacks target a player's device or account through game communication or by using information exposed through a game. These attacks are closest to traditional security attacks but leverage games instead of generic applications. Repeated, successful attacks can have highly negative impact on use and perception of the affected games.

Specific examples of device attacks are:

 * Crashing of game through altered communication ("ping of death")
 * Corruption of game state
 * Retrieval of account credentials
 * DDoS attacks against player IP address
 * Temporary game/account lock-out through excessive requests
 * Xbox service throttling due to excessive requests
 * Escalation attack on operating system from game executable
 
 
Device attacks can easily cause issues for players and their devices beyond a single game or outside of games entirely. 

To help protect against these attacks, games are encouraged to:

 * Authenticate all network communication
 * Protect all communication channels
 * Use account linking with platform accounts
 * Use dedicated servers or relays to hide direct player IP addresses
 * Perform fuzz testing on all parsers that use network data
 

While Xbox consoles are hardened to reduce the risk of operating system attacks, the same does not apply to other platforms like PCs. As a result, insecure game communication can be used as an attack vector on the operating system in these environments. Developers are encouraged to consider their game as a potential attack vector, similar to other non-gaming applications that perform network communication.

### Digital Marketplace Attacks & Potential Impact on Revenue

Titles with exploitable commerce vulnerabilities may experience a loss in revenue on in-app purchases. Additionally, titles that earn a reputation for exploitability may experience an overall reduction in revenue due to impacts on player interest.

## See also

[Microsoft Security Development Lifecycle](https://www.microsoft.com/en-us/securityengineering/sdl/)

[Microsoft OneFuzz](https://github.com/microsoft/onefuzz)
