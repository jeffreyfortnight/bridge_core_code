---
author: sdgmiller
title: "Stats and achievements"
description: "Describes achievements in the GDK and how they differ from Steam achievements."
kindex:
- Stats and achievements
- Xbox services, Stats and achievements
- Xbox services, Stats
- Xbox services, Achievements
- Xbox services, GDK Stats
- Xbox services, GDK achievements
- Xbox services, GDK vs Steam achievements
ms.author: jahiggin
ms.topic: conceptual
edited: 06/27/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# Stats and achievements

In the Microsoft Game Development Kit (GDK) and in Steam, achievements have information like the name, description, icon, and whether it has been unlocked for the
current user, and optionally, the progress toward completing them. Steam also has a stats API that's used by 
games to compare a user's progress to some predetermined target and unlock achievements when these targets are surpassed.

In fact, the Microsoft Game Development Kit (GDK) actually has two achievement APIs: *event-based* (previously called *Achievements 2013*) and
*title-managed* (previously called *Achievements 2017*). While both systems are viable options, title-managed
achievements/stats will be much more familiar to you if you're coming from Steam and will match the existing logic
that's likely present in your game. For this reason, we'll describe that API in this topic. For more
information about the differences between the two APIs, see 
[Event-based vs. title-managed Achievements](https://learn.microsoft.com/gaming/gdk/_content/gc/live/features/player-data/achievements/live-achievements-eb-vs-tm). The following table shows an overview of the differences
between achievements in the Steamworks API and the Microsoft Game Development Kit (GDK).

<table>
    <tr>
        <th>Steamworks SDK</th>
        <th>Microsoft Game Development Kit (GDK) (title-managed achievements)</th>
    </tr>
    <tr>
        <td>
            <ul>
                <li>Stats track user progress, and achievements only contain metadata.</li>
                <li>API keeps track of each stat's current value.</li>
                <li>Call <code>RequestUserStats</code> at game load to get stats/achievements from the server. Subsequent calls to <code>GetStat</code>/<code>GetAchievement</code>/and so on return cached values.</li>
                <li>Calling <code>SetStat</code>/<code>SetAchievement</code> updates these values locally. Call <code>StoreStats</code> to persist the data on the server.</li>
                <li>Client needs to keep track of whether an update to the user's progress unlocks the achievement.</li>
                <li>Stat values can be integers, floats, or sliding window averages.</li>
                <li>Has APIs to get global achievement completion percentage/global stats.</li>
                <li>No validation is done on stat values that are updated through the API.</li>
            </ul>
        </td>
        <td>
            <ul>
                <li>Achievements hold metadata and progress, but games also store progress elsewhere for easier access when calculating new progress values.</li>
                <li>Your game keeps track of the current value for each stat.</li>
                <li>Achievement data is loaded on demand, not with an initial "pull" from the server.</li>
                <li>All calls to update an achievement hit the server. There's no need to call a syncing function after updating.</li>
                <li>The API automatically unlocks an achievement when its progress reaches >= 100 percent.</li>
                <li>Achievement progress values are always integer percentages (1&ndash;100).</li>
                <li>Doesn't have APIs for global achievement completion percentage.</li>
                <li>Achievement progress is monotonically increasing. Sending a lower value than the current progress causes progress to remain unchanged.</li>
            </ul>
        </td>
    </tr>
</table>

To use the title-managed achievements APIs, you need to create an Xbox services Context handle. This can be
done by using the [XblContextCreateHandle](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/live/xsapi-c/xbox_live_context_c/functions/xblcontextcreatehandle) function and an `XUserHandle` from [XUserAddResult API](https://learn.microsoft.com/gaming/gdk/_content/gc/system/overviews/user/xuser_howto_best_practice_signing_in)
 (from the [User authentication and ownership](./user-authentication-and-ownership.md) topic). 

## Keeping track of achievement progress
In the Steam API, you can use the `ISteamUserStats::GetStat`/`ISteamUser::SetStat` API to keep track of a user's progress
toward an achievement, making the values stored in the Steam Stats API the source of truth for what the current progress
value is.

With title-managed achievements, your game is the single source of truth and must keep track of the user's current
progress on its own. Updating the current progress in the cloud with an API call is done as a sort of "check in" and is
used to show a user's progress in some surfaces across the Xbox ecosystem. There isn't specific guidance on where the
current progress value should live, but many games choose to store it in their save file (and in the cloud), while
others might store it on their own backend service. Be sure to keep the values between the cloud and your game's
internal stat management system in sync with each other.

## Enumerating all achievements
To get all a user's stats with the Steamworks API, you would usually call `ISteamUserStats::RequestUserStats` to pull
the latest stats from the server. After it has fired its corresponding callback, you could then iterate through each
achievement by its API name by using the `ISteamUserStats::GetStat`/`ISteamUserStats::GetAchievement` functions and
initializing the game state by using the data they returned.

With the Microsoft Game Development Kit (GDK), you can simply use the [XblAchievementsGetAchievementsForTitleIdAsync](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/live/xsapi-c/achievements_c/functions/xblachievementsgetachievementsfortitleidasync) function and then use the data
in each achievement object in the array provided as the Out parameter of
[XblAchievementsResultGetAchievements](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/live/xsapi-c/achievements_c/functions/xblachievementsresultgetachievements) to initialize your game state. Each
achievement is provided as an [XblAchievement](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/live/xsapi-c/achievements_c/structs/xblachievement) struct. For more information about the data it contains, see [its reference topic](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/live/xsapi-c/achievements_c/structs/xblachievement).

### Steamworks
```cpp
void MyGameClass::Initialize()
{
    // ...
    SteamUserStats()->RequestCurrentStats();
    STEAM_CALLBACK( MyGameClass, OnUserStatsReceived, UserStatsReceived_t );
}

void MyGameClass::OnUserStatsReceived()
{
    // Iterate over stats/achievements, and initialize any necessary game data.
    // Assume that m_achievementIds is an array of "API names" for achievements.
    for (int i = 0; i < m_achievementIds.length; i++)
    {
        const char *achievementName = SteamUserStats()->GetAchievementDisplayAttribute(m_achievementIds[i], "name");
        const char *description = SteamUserStats()->GetAchievementDisplayAttribute(m_achievementIds[i], "desc");
        bool hidden = SteamUserStats()->GetAchievementDisplayAttribute(m_achievementIds[i], "hidden");
        bool isUnlocked;
        SteamUserStats()->GetAchievement(m_achievementIds[i], &isUnlocked);
        // Do any necessary achievement initialization...
    }
}
```

### Microsoft Game Development Kit (GDK)
```cpp
auto asyncBlock = std::make_unique<XAsyncBlock>();
asyncBlock->context = nullptr;
asyncBlock->callback = [](XAsyncBlock* asyncBlock)
{
    // Take over ownership of the XAsyncBlock*
    std::unique_ptr<XAsyncBlock> asyncBlockPtr{ asyncBlock }; 

    XblAchievementsResultHandle resultHandle;
    auto hr = XblAchievementsGetAchievementsForTitleIdResult(asyncBlock, &resultHandle);

    if (SUCCEEDED(hr))
    {
        const XblAchievement* achievements = nullptr;
        size_t achievementsCount = 0;
        hr = XblAchievementsResultGetAchievements(resultHandle, &achievements, &achievementsCount);

        for (size_t i = 0; i < achievements.length; i++)
        {
            auto name = achievement[i].name;
            char description[256];
            char progress[4] = "100";
            if (achievement[i].progressState == XblAchievementProgressState::Achieved)
            {
                strcpy(description, achievement[i].unlockedDescription);
            }
            else
            {
                strcpy(description, achievement[i].lockedDescription);
                strcpy(progress, achievement[i].progression.requirements[0].currentProgressValue);
            }
            // Use this data to initialize achievements...
        }

        // When you're done with the handle, close it. This will free the achievements list 
        // from memory.
        XblAchievementsResultCloseHandle(resultHandle);
        achievements = nullptr; 
        // Instead, you couldn't close the handle and store it.  
        // If you needed to copy the handle, call XblAchievementsResultDuplicateHandle()
    }
};

// Assume m_xblContext is an Xbox services Context handle that has been initialized properly.
uint64_t xuid;
XblContextGetXboxUserId(m_xblContext, &xuid);

HRESULT hr = XblAchievementsGetAchievementsForTitleIdAsync(
    m_xblContext,
    xuid, 
    m_titleId, // Assume this is a uint32_t holding your game's title ID.
    XblAchievementType::Persistent, // achievementType: You probably want to use XblAchievementType::Persistent.
    false, //unlockedOnly: If true, returns only unlocked achievements.
    XblAchievementOrderBy::DefaultOrder, // orderBy: How to order the incoming achievements list. 
    0, // skipItems: The number of achievements to skip. 
    0, // maxItems: Set to 0 to get all achievements/disable pagination.
    asyncBlock.get()
);
if (SUCCEEDED(hr))
{
    // The call succeeded, so release the std::unique_ptr ownership of XAsyncBlock* since the callback will take over ownership.
    // If the call fails, the std::unique_ptr will keep ownership and delete the XAsyncBlock*
    asyncBlock.release();
}
```

For more information about title-managed achievements, see [Getting title-managed Achievements](https://learn.microsoft.com/gaming/gdk/_content/gc/live/features/player-data/achievements/title-managed/how-to/live-how-to-get-achievements).

## Updating an achievement's progress and unlocking achievements
In the Microsoft Game Development Kit (GDK) and in Steam, the game's code determines when an achievement should be unlocked. With the Microsoft Game Development Kit (GDK),
setting an achievement to a progress of 100 unlocks it. The following table shows an
overview of the steps that are required to update a user's progress on a specified achievement with both APIs.

<table>
    <tr>
        <th>Steamworks SDK</th>
        <th>GDK (title-managed achievements)</th>
    </tr>
    <tr>
        <td>
            <ol>
                <li>Call <code>ISteamUserStats::GetStat</code> to get the current stat value.</li>
                <li>Use the value returned by <code>ISteamUserStats::GetStat</code> to calculate the updated stat value.</li>
                <li>Call <code>ISteamUserStats::SetStat</code> to locally update the stat value.</li>
                <li>Check if the new value is equal to or in excess of the target value for an achievement.</li>
                <ul>
                    <li>If so, call <code>ISteamUserStats::SetAchievement</code> to unlock the achievement.</li>
                    <li>Otherwise, wait until a break in game action (such as a checkpoint or a user save action) and call <code>ISteamUserStats::StoreStats</code> to "push" the stats updated with <code>ISteamUserStats::SetStat</code>to the server.</li>
                </ul>
            </ol>
        </td>
        <td>
            <ol>
                <li>Get the user's current progress for the achievement.</li>
                <li>Use this value to calculate the new percent completion as an unsigned integer of 1&ndash;100.</li>
                <li>Update the value with <code>XblAchievementsUpdateAchievementAsync</code>. If the new value is == 100, the achievement is unlocked.</li>
                <ul>
                    
                </ul>
                <li>Store the updated/recalculated progress value so it can be used in future progress calculations.</li>
            </ol>
        </td>
    </tr>
</table>


Following is a code example for an `UpdateAchievement` method, implemented in both SDKs, that takes in an achievement ID/API
name (and stat API name in Steam), how much to increment the achievement by, what the target value is to unlock that
achievement, and updates the progress and unlocks the status of the achievement accordingly.

### Steamworks
```cpp
void MyGame::UpdateAchievement(const char *achievementApiName, const char *statApiName, int diff, int target)
{
    bool isCompleted;
    int value;
    bool result = SteamUserStats()->GetAchievement(achievementApiName, &isCompleted);
    if (!result) {
        // Handle error.
    }

    result = SteamUserStats()->GetStat(statApiName, &value);
    if (!result) {
        // Handle error.
    }

    SteamUserStats()->SetStat(statApiName, value + diff);
    
    if (!isCompleted && value + diff >= target)
    {
             // Unlock the achievement.
        SteamUserStats()->SetAchievement(achievementApiName);
        SteamUserStats()->StoreStats();
    }
}

// At the next checkpoint...
if(!SteamUserStats()->StoreStats()) {
    // Handle error.
}
```

### Microsoft Game Development Kit (GDK)
```cpp
void MyGame::UpdateAchievement(const std::string& achievementId, int diff, int target)
{
    // Assume this function returns the specified achievement's progress from wherever you're storing it.
    auto previousValue = MyGetAchievementProgress(achievementId);
    // If you're storing progress elsewhere, make sure to update it there, too! Again, we're assuming 
    // that this is a function you've written to update the progress value wherever it's stored.
    MySetAchievementProgress(previousValue + diff);
    // Calculate the percent of the target that the user has reached after adding the value of diff.
    uint32_t percentComplete = (previousValue + diff) / target;

    auto async = std::make_unique<XAsyncBlock>();
    async->context = nullptr;
    async->callback = [](XAsyncBlock *async)
    {
        // Take over ownership of the XAsyncBlock*
        std::unique_ptr<XAsyncBlock> asyncBlockPtr{ async }; 

        HRESULT result = XAsyncGetStatus(async, true);

        if (SUCCEEDED(result))
        {
            // Success!
        }
        else
        {
            if (result == HTTP_E_STATUS_NOT_MODIFIED)
            {
                // The achievement was already completed or it was previously
                // set to a higher value, so it's unchanged.
            }
            else
            {
                // Handle error.
            }
        }
    };

    // Assume m_xblContext is an Xbox services Context handle that has been initialized properly.
    uint64_t xuid;
    XblContextGetXboxUserId(m_xblContext, &xuid);
    HRESULT hr = XblAchievementsUpdateAchievementAsync(
        m_xblContext,
        xuid,
        achievementId.c_str(),
        percentComplete,
        async
    );

    if (SUCCEEDED(hr))
    {
        // The call succeeded, so release the std::unique_ptr ownership of XAsyncBlock* since the callback will take over ownership.
        // If the call fails, the std::unique_ptr will keep ownership and delete the XAsyncBlock*
        asyncBlock.release();
    }
}
```

For more information about title-managed achievements, see [Updating title-managed Achievements](https://learn.microsoft.com/gaming/gdk/_content/gc/live/features/player-data/achievements/title-managed/how-to/live-how-to-update-achievements).


## Offline achievements
Unlocking an Xbox achievement doesn't require a network connection. It automatically unlocks with the 
server later without additional code if the user isn't connected to Xbox network (also known as Xbox Live).

## Getting another user's achievements
To get another user's achievements, you can simply call the
[XblAchievementsGetAchievementsForTitleAsync](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/live/xsapi-c/achievements_c/functions/xblachievementsgetachievementsfortitleidasync)/[XblAchievementsGetAchievementAsync](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/live/xsapi-c/achievements_c/functions/xblachievementsgetachievementasync)
functions with the Xbox User ID (XUID) of the user whose achievements you want to fetch. This is similar to using the 
`ISteamUser::RequestUserStats`, `ISteamUserStats::GetUserStat`, and `ISteamUserStats::GetUserAchievement` functions in Steam.

## Resetting achievements
Unlike the Steamworks API's `ISteamUserStats::ResetAllStats`, which can be used to reset the user's progress on all 
their stats and&mdash;if specified&mdash;achievements, the Microsoft Game Development Kit (GDK) has no documented ability to programmatically reset achievement progress or unlock
status. Attempting to call
[XblAchievementsUpdateAchievementAsync](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/live/xsapi-c/achievements_c/functions/xblachievementsupdateachievementasync) with a progress value of 0 
leaves the progress value unchanged.
However, you can use the [Player Data Reset tool (XblPlayerDataReset.exe)](https://learn.microsoft.com/gaming/gdk/_content/gc/live/test-release/tools/live-player-data-reset) when testing to
accomplish this.


## Rate limiting
When updating achievement progress, be careful to avoid hitting the Xbox Services API (XSAPI) too often, because it may cause your game
to hit its rate limit. This can cause unexpected behavior and a bad experience for your users.

For achievements that track stats that are frequently updated, try batching API calls to be fired after a certain number
of events happen or to update on the server at a certain time interval.

You can debug your API calls by using the [Xbox services Trace Analyzer (XblTraceAnalyzer.exe)](https://learn.microsoft.com/gaming/gdk/_content/gc/live/test-release/tools/live-trace-analyzer).


For more information about rate limiting on Xbox services, see [Fine-Grained Rate
Limiting](https://learn.microsoft.com/gaming/gdk/_content/gc/live/test-release/best-practices/live-fine-grained-rate-limiting).

