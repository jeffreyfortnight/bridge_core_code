---
title: "Rapid performance investigation with​ GPU Trace"
description: "Introduces GPU Trace, a new PIX capture type for games running on Xbox Series consoles"
kindex: 
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# Rapid performance investigation with​ GPU Trace

[Presentation video](https://developer.microsoft.com/en-us/games/events/devdays/en-dev-days-2024/rapid-performance-investigation-with-gpu-trace/)

## Abstract

This talk introduces GPU Trace, a lightweight GPU capture that reduces developer iteration time for performance analysis. GPU Trace captures title performance data without the overhead of running analysis and helps address some problems that arise because of non-determinism in regular GPU captures. Some examples on how to use GPU Trace to find performance bottlenecks in games are also provided.

## Summary

* Introduction to GPU Trace: GPU Trace, a lightweight GPU capture tool, actively records GPU occupancy and performance counter data without interrupting or stopping the game.
* Challenges addressed by GPU Trace: GPU Trace significantly cuts down developer iteration time for performance analysis and effectively manages non-determinism in GPU capture playback.
* Using GPU Trace: the tool offers options to set capture duration and counter rates, and it actively saves the data to a capture file on the hard drive.
* Navigating GPU Trace: the tool features various timeline lanes, such as GPU Work Lane, GPU Contexts Lane, GPU Occupancy Lanes, and Streaming Counter Lanes, for in-depth performance analysis.
* Examples: showcases practical applications, such as pinpointing command list submission delays, combining occupancy and counter data, achieving true asynchronous work overlap, and identifying waves with low active threads.
* Requirements for GPU Trace: GPU Trace is available for titles built using the March 2023 Microsoft Game Development Kit (GDK) or later and requires specific hardware and software.
* Resources: provides links to documentation and feedback and acknowledges the contributions of its creators.

## Learning objectives

* Understand what GPU Trace is and its purpose.
* Get to know the challenges that GPU Trace addresses.
* Learn how to take a GPU Trace capture.
* Navigate the GPU Trace view effectively.
* Analyze practical examples to diagnose performance issues.
* Know the requirements for using GPU Trace.
* Access resources for further information and feedback.