# Unreal Engine Workflow Tools

![Adventure Game Locomotion System (AGLS)](Docs/agls-banner.webp)

*Built on top of the Adventure Game Locomotion System (AGLS) by JakubW. Image © its author.*

A personal portfolio project, built in my free time alongside my university studies.

## About

The goal of this project is to make working in Unreal Engine faster and easier for **designers and artists**. That means tools, utilities and editor improvements that remove friction from day-to-day work, so less time goes into fighting the editor and more into creating.

This is an ongoing work in progress: features are added and refined as I go.

## Tech

- Unreal Engine 5.7
- C++ (`Source/`) and Blueprints

## What's in this repository

Only my own code and the project configuration are published here.

The project is built on top of paid third-party content: the **AGLS** package and its plugins, plus various marketplace assets. Their licences don't allow redistribution, so they are **not included**:

- `Content/`: not included (contains licensed assets)
- `Plugins/`: not included (paid AGLS / JakubW plugins)

## Building the project

1. Install **Unreal Engine 5.7** and **Visual Studio** with the *Game development with C++* workload.
2. Get your own copy of the AGLS package and copy its `Plugins/` (and `Content/` if needed) into the project folder.
3. Right-click `AGLS.uproject` → **Generate Visual Studio project files**.
4. Open the generated solution and build the `Development Editor` configuration, or simply open `AGLS.uproject` and let the editor compile.

Without the AGLS plugins the project will not compile, because `AGLS.uproject` depends on them.
