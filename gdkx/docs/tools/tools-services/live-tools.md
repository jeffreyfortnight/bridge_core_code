---
title: "Development tools for Xbox services"
description: "Tools to help develop and test an Xbox services-enabled title."
kindex:
- Development tools for Xbox Live
- Xbox services, Development tools for Xbox services
- Xbox services, develop and test
ms.topic: conceptual
ms.assetid: 380a29bf-41a7-4817-9c57-f48f2b824b52
ms.localizationpriority: medium
author: joannaleecy
ms.author: joannaleecy
ms.date: '08/11/2026'
edited: 08/11/2026
permissioned-type: public
---

# Development tools for Xbox services

Various tools in the GDK can help you develop for Xbox services.

To get these Xbox services development tools, launch a GDK console or call the tools directly in the GDK bin folder.

Many of these tools are also available using this [aka.ms link](https://aka.ms/xbltools) or in the [Xbox Service Developer Tools GitHub](https://github.com/Microsoft/xbox-live-developer-tools) repo.

To create your own custom tooling, you can use Microsoft.Xbox.Service.DevTools.dll in the GDK or the [Dev Tools library source code](https://github.com/microsoft/xbox-live-developer-tools/tree/main/Microsoft.Xbox.Service.DevTools).

## Xbox service tools

[Config as Source tools (XblConfig.exe)](./live-config-as-source.md)  
Enables advanced users to integrate their tools with Xbox configuration services.  
  
[Xbox Connected Storage tool (XblConnectedStorage.exe)](../gdk-dev\console-dev\overviews\file-system/storage.md)  
The connected Storage tool enables developers to download save data from their titles.  
  
[Global Storage tool (GlobalStorage.exe)](../gdk-dev\console-dev\overviews\file-system/storage.md)  
GlobalStorage.exe is used to manage title global storage in test sandboxes, before publish to RETAIL.  
  
[Multiplayer Session History Viewer (MultiplayerSessionHistoryViewer.exe)](./live-mp-session-history-viewer.md)  
Shows a historical timeline of all changes over a multiplayer session document's history.  
  
[Player Data Reset tool (XblPlayerDataReset.exe)](./live-player-data-reset.md)  
Resets a player's data in test sandboxes.  
  
[Test Account tool (XblTestAccountGui.exe)](./live-xbox-live-account-tool.md)  
Sets up existing test accounts for testing game scenarios.  
  
[Test Account command-line tool (XblTestAccount.exe)](./live-test-account-tool.md)  
Command-line tool to sign in an XBOX test account and manage its privileges and privacy settings in a sandbox.  
  
[Developer Account tool (XblDevAccount.exe)](./live-dev-account-tool.md)  
Manages authentication of a developer account and saves the credentials to be used across other Xbox services executables.  
  
[PC Sandbox Switcher (XblPCSandbox.exe)](./live-pc-sandbox-switcher.md)  
Command-line tool that helps manage the Xbox Live sandbox on PC.  
  
[Trace Analyzer (XblTraceAnalyzer.exe)](./live-trace-analyzer.md)  
Reviews the service calls made by a title.

[XBOX Multiplayer Analysis Tool (XMAT)](./live-xbox-multiplayer-analysis-tool.md)
Captures, inspects, analyzes, and modifies network traffic from XBOX development consoles and Windows PCs.

[Using Fiddler to inspect web service calls](./live-fiddler-inspect-web-calls.md)  
Using Fiddler to log and troubleshoot Xbox Live service calls.  
  
[Store Development Entitlement Tool (DevEntitlementTool.exe)](./live-dev-entitlements-tool.md)
Command-line tool to query, add, and remove Microsoft Store entitlements to/from Xbox test accounts in sandbox.



