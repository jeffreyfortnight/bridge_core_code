---
title: "Getting the most out of the Xbox shader compiler"
description: "Insights into the Xbox shader compilers, their purposes, and the benefits of various shader features."
kindex: 
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

# Getting the most out of the Xbox shader compiler

[Presentation video](https://developer.microsoft.com/games/events/devdays/en-dev-days-2024/getting-the-most-of-out-the-xbox-shader-compiler/)

## Abstract

Every Xbox title uses the shader compiler, but not every title uses it to the best advantage. We discuss how the shader compiler is built and deployed for console. We cover the latest in language version and shader model. We enumerate some useful, lesser-known shader directives. And we show how to obtain and resolve shader PDBs for the best tools experience.  

## Summary

* Locations of Xbox shader compiler files: the various directories containing dxc.exe and dxcompiler*.dll files are meticulously documented.
* Compiler composition: the shader compiler's front end and back end components are detailed, along with GitHub resources for further exploration.
* Runtime warnings: a list of warnings to help you avoid runtime recompilation.
* Recompilation examples: practical examples of avoiding recompilation processes are shared, offering valuable insights into best practices.
* High-level shader language (HLSL): details on HLSL 2021 features and porting examples are discussed.
* Shader models: information on Shader Models 6.6 to 6.8 is presented.
* Directives: useful HLSL Xbox directives and intrinsics are outlined.
* Shader pdbs: How to obtain and use them.

## Learning objectives

* Understand the history and updates of the Xbox shader compiler.
* Learn about the locations of various Xbox shader compiler files.
* Gain knowledge about the precompilation and recompilation processes.
* Explore the makeup of the shader compiler's front end and back end.
* Identify runtime recompilation warnings to avoid them.
* Review practical examples of recompilation processes.
* Understand the features and upgrades of HLSL 2021.
* Learn about Shader Models 6.0 to 6.8 and their new features.
* Familiarize yourself with useful HLSL Xbox directives and intrinsics.
