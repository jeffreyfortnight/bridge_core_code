---
title: "GPU debugging tips and tricks"
description: "Provides an overview of various GPU debugging options for game development."
kindex: 
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# GPU debugging tips and tricks

[Presentation video](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/gpu-debugging-tips-and-tricks/)

## Abstract

You might see game development issues such as rendering corruption, glitches, GPU hangs, and page faults. GPU hangs can also occur after releasing a game. Apart from hangs, you as a shader author might want to step through your complex shaders to identify bugs. This talk illustrates a wide range of GPU debugging tips and tricks for all these scenarios. These debugging options include detecting shader exceptions as they happen, inspecting them offline, and investigating hangs in real-time as well as postmortem and on-demand shader debugging . These options both reduce game development time and cost, and increase game quality and reliability.

## Summary

* Challenges: explores hurdles such as shader bugs, shader exceptions and GPU hangs during graphics development as well as post-release GPU hangs
* Benefits: focuses on minimizing graphic issues and GPU hang risks
* Best practices: emphasizes validation, GPU capture checklist, and exception detection
* Exception detection: describes detecting exceptions, including numeric, division by zero, overflow, underflow, and memory violations. Describes debugging the exceptions in real-time as well as offline with GPU captures. Also shares developer stories for successfully capturing texture corruption and unintended GPU memory overwrite
* GPU hang investigation: discusses techniques for investigating GPU hangs during and after game development
* On-demand live debugging: describes the activation and features of live debugging on-demand outside of exception and hang scenarios
* Takeaways: summarizes when to use which techniques and provides references for extended learning

## Learning objectives

* Understand the challenges of debugging graphics issues and investigating GPU hangs. 
* Learn real-time shader debugging techniques to catch shader exceptions and investigate shader related GPU hangs.
* Identify shader exceptions in GPU captures.
* Investigate GPU hangs during both development and retail phases.
* Compare live shader debugging with offline debugging.
* Utilize tools like PIX for detecting and debugging exceptions.
* Enable and perform live debugging on-demand to investigate shader bugs or check execution flow.
* Understand developer responsibilities for live debugging, including allowing title-PIX communication and using validated or instrumented drivers.
* Conduct effective postmortem investigations of GPU hangs to locate the root cause.