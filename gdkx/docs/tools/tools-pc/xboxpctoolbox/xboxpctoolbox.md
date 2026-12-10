---
author: mkmsft1
title: "XBOX PC Toolbox"
description: "Configure and manage Windows devices for remote game development with XBOX PC Toolbox."
ms.author: megankairiss
ms.topic: article
edited: 09/11/2026
ms.date: '09/11/2026'
permissioned-type: public
---

# XBOX PC Toolbox

> [!IMPORTANT]
> The XBOX PC Toolbox app is in preview. Download it from the [Microsoft Store](https://aka.ms/toolboxinstaller) on Windows.

XBOX PC Toolbox streamlines setup and management of Windows devices for remote game development. Use the app to configure development and target devices, pair them securely, install required tools and add-ons, and connect to paired devices for deployment and iteration.

> [!NOTE]
> We value your feedback. To suggest features or report problems, select **Send Feedback** in the app.

* [User Interface](#user-interface)
* [Using XBOX PC Toolbox](#using-xbox-pc-toolbox)
* [Send Feedback](#send-feedback)

## User interface

The XBOX PC Toolbox app interface includes these main areas:

* **Device Workspace**: Discover paired devices, install tools, and connect for remote workflows like launching, deploying, and terminating apps.
* **Pair device**: Add a new device by entering its alias, IP address or device name, username, and a unique PIN. If you don't use the PIN within 2 minutes, the app generates a new one.
* **Connect**: On a paired Fully Managed target device, select **Connect** to open a remote PowerShell session. The button isn't available for Lightweight target devices. Use `wdRemote` from a command-line terminal on your development PC to deploy, launch, or terminate games on either target-device type.
* **Install tools**: Install development tools on your PC or remote target device.
* **Settings**: Use the settings icon in the navigation bar to view your device information, access release notes, send feedback, or troubleshoot and reset XBOX PC Toolbox. Use the gear icon on each paired device to unpair it, edit the device name, or update connection settings.

![Screenshot of the XBOX PC Toolbox app interface](pctoolbox-ui.png)

> [!NOTE]
> XBOX PC Toolbox supports gamepad navigation. You can use a gamepad to move through screens, select options, and complete setup flows the same way you would with a keyboard. The app consistently manages focus across all screens, including error and success dialogs.

## Using XBOX PC Toolbox

### Get started

1. Download XBOX PC Toolbox from the Microsoft Store on Windows.
1. Pair your devices and complete setup.
1. Begin using your remote development environment.

### Prerequisites

* Both devices must run the latest version of Windows Home or Pro.
* Sign in to the remote target device by using your personal Microsoft account (MSA).
* You need administrator privileges on both devices.
* Both devices must be on the same wired or wireless network.
* Avoid custom sandbox environments from the Microsoft Store.

### Deploy a game build

XBOX PC Toolbox installs the command-line tool `wdRemote.exe` on your development PC and `wdEndpoint` on the remote target device. To deploy your game:

``` wdRemote /action:deploy /device:mypc1 /source:c:\game /destination:gamedir ```

This command copies your game files incrementally to the remote targetâ€™s game directory.

> [!NOTE] 
>The default directory is: 
> ``` C:\ProgramData\Microsoft\GDK\wdEndpoint\gameroot\GameDir ```

### Launch a game

After deployment, launch the game on the remote target device:

``` wdRemote /action:launch /device:mypc1 /path:gamedir\game.exe ```

The game starts on the remote target hardware.

### Terminate a game

To end the running game:

``` wdRemote /action:terminate /device:mypc1 ```

### Troubleshoot and reset

In **Settings**, select **Troubleshoot and Reset**, and then choose the option that best fits your situation:

![Screenshot of the Troubleshoot and Reset options in XBOX PC Toolbox](troubleshoot-and-reset.png)

* **Check XBOX PC Toolbox Configuration**: Checks whether settings and components managed by XBOX PC Toolbox are configured correctly. This option doesn't make any changes. Results and recommended fixes appear on the **Home** screen.
  ![Screenshot of a successful XBOX PC Toolbox configuration check result on the Home screen](configuration-check-results.png)
* **Repair XBOX PC Toolbox Installation**: Checks the required XBOX PC Toolbox components and reapplies the configuration for your current device role. Your device role, pairings, keys, and saved XBOX PC Toolbox data are preserved. Use this option when setup is incomplete or no longer working correctly.
* **Start over with XBOX PC Toolbox**: Removes your device role, pairings, keys, and configuration, and then returns you to first-run setup. Use this option to change your device role or completely redo XBOX PC Toolbox setup.

> [!WARNING]
> **Start over with XBOX PC Toolbox** removes all pairings and keys from the device.

## Send feedback

Report issues or suggest improvements using the **Feedback Hub** in the XBOX PC Toolbox app:

1. Select **Send Feedback** from the appâ€™s title bar.
1. Choose **Report a Problem**.
   ![Screenshot of the Send Feedback drop-down menu in feedback hub](Feedback-icon.png) 
1. Enter your feedback details and select **Next**.
   ![Screenshot of the feedback dialog box in XBOX PC Toolbox app](feedback-1.png)
1. Choose a category: **Problem** or **Suggestion** under Gaming and Xbox > Developer Tools, then select **Next**.
   ![Screenshot of the category in feedback hub](feedback-2.png)
1. Add new feedback or select a matching option.
1. If the issue blocks your workflow, check the box and select the best description.
   ![Screenshot of feedback hub](feedback-3.png)
1. Attach files if needed and select **Submit**.
   ![Screenshot of the final tab in Feedback hub](feedback-4.png)


For a detailed walkthrough on how to start provisioning and iterating on remote Windows devices via the XBOX PC Toolbox app, see the [XBOX PC Remote Tools how-to guide](../../../gdk-dev/pc-dev/tutorials/get-started-with-remote-devices/remote-win-gamedev-how-to-use-tools.md).

For the latest updates, see the [XBOX PC Remote Tools release notes](../../../gdk-dev/pc-dev/tutorials/get-started-with-remote-devices/release-notes/rwd-release-notes-2609.md).

