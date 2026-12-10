---
author: M-Stahl
title: "Using the Microsoft Game Development Kit documentation"
description: "Describes using Microsoft Game Development Kit documentation."
kindex:
- documentation, using the Microsoft Game Development Kit documentation
ms.topic: article
edited: 00/00/0000
ms.date: '08/07/2022'
permissioned-type: private
---

# Using the Microsoft Game Development Kit documentation

Documentation for the Microsoft Game Development Kit (GDK) is available in different forms and locations.  

## Online documentation

A large portion of the Microsoft Game Development Kit (GDK) documentation is publicly available online at [https://aka.ms/gamedevdocs](https://aka.ms/gamedevdocs), which makes the information searchable both on the site and via public search engines.  

Some of the Microsoft Game Development Kit (GDK) documentation still remains both proprietary to the Xbox console and sensitive in areas around graphics (hardware IP), storage capabilities, some audio interfaces, memory management, and security. This information can be found by browsing the private repository [https://aka.ms/gdkxdocs](https://aka.ms/gdkxdocs). Note that this site does not include search support.  

## Offline documentation

Offline documentation in .CHM file format can be installed to your computer as part of installing the Microsoft Game Development Kit (GDK). Documentation in this form has the advantage of search and indexing support included as part of the .CHM file format.  

Offline documentation is also available for download in both .CHM and Markdown formats. The files may be downloaded and viewed by following these steps:  
1. Navigate to the [Game Development Kit (GDK) downloads](https://aka.ms/gdkdl) site.  
2. Under **Select file type**, choose "GDK" and press **Confirm**.  
3. Under **Select build/version number**, choose "Microsoft *release month release year* 2021 GDKX (CHM Docs Only)" and press **Confirm**.  
> [!NOTE] 
> *To download the offline documentation in Markdown format, choose "Microsoft release month release year GDKX (Markdown Docs Only)"*
4. Press **Download Now** and wait for the .ZIP file to finish downloading.  
5. Navigate to the downloads folder and extract the file(s) from the zipped folder.  

If you've downloaded the documentation in Markdown format, you'll need to follow these additional steps:
1. In the extracted folder, open the "Markdown" subfolder.  
2. Open the `site-map.md` file using an editor that supports Markdown rendering. We recommend using [VS Code](https://code.visualstudio.com/) to ensure full functionality in the rendered Markdown.  
3. Render the site map to navigate between topics, just as you would do with the .CHM file.  

Searching the documentation in Markdown format requires you to use "Find" or "Find in Files" in your editor.
