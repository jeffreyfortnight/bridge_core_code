---
author: aablackm
title: "PIX Shader Explorer"
description: "Describes how to use PIX to analyze shader performance"
kindex:
- PIX, Shader Explorer Overview
- PIX Shader Explorer Overview
- Shader Explorer Overview (PIX)
ms.author: jobrow
ms.topic: article
edited: 00/00/0000
ms.date: '08/24/2023'
permissioned-type: private
---

# PIX Shader Explorer

PIX has the capability to provide insights to the factors that affect shader performance, such as GPR pressure, variable to register mappings, register lifetimes, instruction execution costs, instruction issue rates, and more. Iterate on your shaders, generate performance data, and validate the effects of changes. Shader Explorer is available beginning with Xbox Series X&#124;S.

## Create a new project from a shader file or PDB

A Shader Explorer project can be created by opening a shader source file (.hlsl) or debug info file (.pdb) from PIX.

Opening a shader source file will import the shader source into the project, but you must specify the compilation arguments via the **Compiler Options** tab in the **Source** view.

Opening a debug info file will import the shader source and the compilation arguments from the original compilation. These can be edited via the **Compiler Options** tab in the **Source** view.

You can save the resulting project by selecting **Home** > **Save**. (The keyboard shortcut is Ctrl+S.)

## Create a new project from a GPU Capture

A Shader Explorer project can be created by exporting a shader from the **Pipeline** view in a GPU Capture. Navigate to the shader of interest and click the **Export to Project** button under the Shader Explorer section in the **Commands** panel in the **Pipeline** view. Exporting requires the shader debug info (PDB) to be loaded, which provides the shader sources.

You can save the resulting project by selecting **Home** > **Save**. (The keyboard shortcut is Ctrl+S.)

## Generate performance data

Once you have opened a Shader Explorer project, the next step is to generate the performance data. This requires a compilation of the shader (with some additional flags added automatically by PIX) to generate the performance data. Click the **Compile** button in the **Source** view.

![Screenshot of the source view showing the location of the compile button](pix_shader_explorer_compile.png)

If you wish to use a different compiler than the one that ships with PIX, edit the **Compilers Path** field in the **Compiler Options** tab of the **Source** view.

![Screenshot of the source view showing where the compilers path field can be modified](pix_shader_explorer_compilers_path.png)

When the compilation is complete, the supplementary views will populate with the data from the compilation. If there were any compilation errors, they will be displayed in the **Errors** panel of the **Source** view. Double click on an error to navigate to the corresponding source location.

![Screenshot of the errors tab showing several compiler errors](pix_shader_explorer_compile_errors.png)

## Register Pressure

Register pressure has a direct impact upon performance by being one of the primary occupancy (number of shader waves in flight) limiters. For runtime occupancy and register pressure, see the **Wave Occupancy** and **VGPR Occupancy** timelines in GPU Captures.

![Screenshot of the wave occupancy and VGPR occupancy timelines in GPU captures](pix_gpu_occupancy.png)

The Shader Explorer register pressure visualization shows the allocation of registers at the block level and at the instruction level. The red slices of the pressure bars indicate an increase in usage at that instruction. Mouse over the pressure visualization to see the usage values for an instruction.

![Screenshot of the mouse over showing the usage values for an instruction](pix_shader_explorer_register_pressure.png)

Use the **Register Types** toggle in the **Options** panel in the **Block Disassembly** view to configure which register types are displayed (SGPR, VGPR, or both).

![Screenshot of the visualizations option showing where to configure the register types](pix_shader_explorer_disasm_options.png)

<a id="PixShaderExplorerRegisterLifetimes"></a>

## Register Lifetimes

Register lifetimes indicate the parts of a shader where a register is in use. When registers are in use and an instruction requires additional registers, more registers must be allocated, thus increasing the register pressure and potentially reducing occupancy.

The Shader Explorer register lifetime visualization shows the lifetimes of each register across the shader. Mouse over the lifetime bars to see how a register is used in a given block. Lifetime bars are colored by the register type (SGPR or VGPR), and a distinct color is used for registers that do not fully span the block. Registers that do not fully span the block, using the formula (!LiveIn OR !Live Out) AND IsRead, are potential registers to target for reducing register pressure.

![Screenshot showing the register lifetime visualization](pix_shader_explorer_register_lifetimes.png)

Use the **Register Types** toggle in the **Options** panel in the **Block Disassembly** view to configure which register types are displayed (SGPR, VGPR, or both).

![Screenshot of the visualizations option showing where to configure the register types](pix_shader_explorer_disasm_options.png)

## Instruction Dependencies

Click on an instruction operand to highlight all uses of the registers used by that operand. Click on an instruction name to highlight all uses of the registers used by all of the instruction's operands.

![Screenshot of highlighted registers](pix_shader_explorer_disasm_dependencies.png)

## Control Flow

A block, also called a basic block or control flow block, is used to split control flow into smaller sections that can be optimized independently. 

The Shader Explorer disassembly is displayed as sections of blocks that can be individually collapsed or expanded. Click on the [-] or [+] link to collapse or expand a block, or right click on the disassembly for the option to collapse or expand all blocks.

Each block links to its successors, which are displayed after the block name. Mouse over a successor to see the control flow type, or click a successor to navigate to it.

![Screenshot of the mouse over showing the control flow type of a successor](pix_shader_explorer_disasm_block.png)

<a id="PixShaderExplorerInstructionColors"></a>

## Instruction Colors

Shader instructions are colored by their category (VALU, SALU, etc.) by default. Use the **Instruction Colors** toggle in the **Options** panel in the **Block Disassembly** view to configure the color mode.

The **Rate** color option enables quickly identifying instructions that issue that issue at a different rate than the default rate (1 instruction per cycle for Xbox Series X&#124;S). Some of these include packed math, F64 VALU, and Transcendental VALU.

![Screenshot showing instructions color coded according to rate](pix_shader_explorer_disasm_color_rate.png)

### Transcendental VALU (Xbox Series X&#124;S)

The VALU unit has two internal math pipelines: normal and transcendental. The normal pipeline issues instructions in 1 clock and the transcendental pipeline issues 32-bit instructions in 4 clocks. 64-bit instructions use both pipelines and issue in 16 clocks. Hardware may issue one VALU instruction per cycle to either pipeline, but not both at the same time. Since the transcendental instructions take multiple cycles to issue, normal and transcendental instructions may overlap execution.

## Navigate between instructions and source

When inline source is enabled (via the **Options panel** in the **Block Disassembly** view), comments will be inserted into the disassembly showing the corresponding source locations.

![Screenshot showing instructions color coded according to rate when inline source is enabled](pix_shader_explorer_disasm_options.png)

![Screenshot showing comments inserted into the disassembly with links to the source view](pix_shader_explorer_inline_source.png)

Click on an instruction name in the **Block Disassembly** view, or the [src] link above the instruction, to navigate to the corresponding location in the **Source** view.

The [src] link represents the deepest level of the callstack and each successive [inl] link represents an inlined location at a higher level of the callstack. Hover over these links to quickly view the corresponding source, or click on these links to navigate to the corresponding location the **Source** view.

![Screenshot showing the source view hoverover when clicking the src link in the disassembly comments](pix_shader_explorer_disasm_link.png)

## Shader Stats

The **Details** panel of the **Block Disassembly** view provides stats for the compiled shader.

**Shader Details**: High level stats for the shader.

**Block Details**: Stats for register usage of the selected block. Click on an instruction in the **Block Disassembly** view to select the block containing the instruction.

**Compiler Stats**: Full output of DxcXboxShaderStatisticsV2 from DXCompiler.

![Screenshot of the compiler stats detail panel](pix_shader_explorer_disasm_details.png)

## Variables and Registers

The **Variables** panel in the **Block Disassembly** view displays variable to register mappings for the selected instruction. Click on an instruction in the **Block Disassembly** view to select it.

![Screenshot of the variables panel with registers selected](pix_shader_explorer_registers.png)

By default, this view displays registers used by input operands for the instruction. To view all live registers at the selected instruction offset, toggle from "Inputs" to "Live". To view a source variable-centric display, toggle from "Registers" to "Variables".

![Screenshot of the variables panel with variables selected](pix_shader_explorer_variables.png)

Click on the corresponding source variable name to navigate to the variable declaration, or click on the Live Start and Live End links to navigate to where the variable comes into scope or leaves scope.

## Data Queries

The **Query** panel in the **Block Disassembly** view provides the ability to write queries against the data contained in the project. Sample queries are provided for reference. Custom queries can be saved and used across Shader Explorer projects.

![Screenshot of the query panel in the block disassembly view](pix_shader_explorer_query.png)

## Revisions

The **Revisions** panel in the **Source** view provides the ability to iterate on multiple version of a shader. Click the **Create New** button to create a copy of the revision that is currently selected.

![Screenshot of the source view showing the location of the revisions panel](pix_shader_explorer_revisions.png)

To compare changes between revisions, right click on the text in the **Block Disassembly** view and select **Compare to Revision**. If you have not configured a text diff tool in the PIX Settings you will be prompted to do so. Provide the path to your preferred text diff tool and any additional arguments, and PIX will provide two files as the first two arguments.

![Screenshot showing the compare to revision menu option in the block disassembly view](pix_shader_explorer_revisions_compare.png)

<a id="PixShaderExplorerShaderTrace"></a>

## Runtime Instruction Cost

Shader Explorer functionality can be extended by incorporating runtime instruction cost data. This data is produced by **Shader Trace** in GPU Captures.

### Shader Trace

In a GPU Capture, identify a draw or dispatch of interest and select it in the **Events** view. Open the **Shader Trace** view, ensure that analysis is running, and then click the **Generate Trace** button.

![Screenshot of a generated trace in the shader trace view](pix_gpu_shadertrace.png)

Once the trace is complete, click on a shader wave corresponding to the shader of interest. The waves are colored by their HW stage.

The **Shader Stats** panel will open and compute the runtime cost for each instruction, averaged across each wave of the shader.

![Screenshot of the shader stats panel](pix_gpu_shadertrace_shaderstats.png)

Once the **Shader Stats** are loaded, the **Export to Project** button will be enabled in the **Options** panel. Click this button to open the shader and runtime instruction cost data in a Shader Explorer project. It can be opened in a new project or as a new revision in an open project. Exporting requires the shader debug info (PDB) to be loaded, which provides the shader sources and compilation arguments.

![Screenshot showing the dialogue window that opens when you click the export to project button](pix_gpu_shadertrace_shaderstats_export.png)

If the wave is comprised of multiple shaders, for example ES+GS, LS+HS, or DXR, you can select which shader stage to export. Shader Explorer currently supports profiling a single shader stage at a time.

You can save the resulting project by selecting **Home** > **Save**. (The keyboard shortcut is Ctrl+S.)

### Instruction-level Performance

Instruction costs will be displayed alongside each instruction when runtime instruction cost data is available.

![Screenshot of pie chart of instruction costs](pix_shader_explorer_disasm_cost_block.png)

![Screenshot of detailed view of an instruction's cost](pix_shader_explorer_disasm_cost_instruction.png)

Use the **Instruction Cost Mode** toggle in the **Options** panel to configure the type of cost displayed (Percent of Longest, Percent of Total, Clocks, Percent Waves Visited, etc.). Hover over an instruction's cost to view a detailed breakdown of the data.

![Screenshot of the menu option for changing the instruction cost mode](pix_shader_explorer_disasm_cost_mode.png)

### Source-level Performance

Instruction costs will be aggregated for source code when runtime instruction cost data is available. Hover over a source line's cost to view a detailed breakdown of the contributing instructions.

![Screenshot of the breakdown of instructions that contribute to a source code runtime instruction cost](pix_shader_explorer_source_cost.png)

Use the **Performance** panel in the **Source** view to configure the source-level visualizations. When **Aggregate** mode is selected, source costs are an aggregate of all instructions that map to the source line, regardless of how many times it was called or where it was called from. This provides a total cost across the entire shader. In this mode, the **Performance** panel displays source code ordered by cost.

![Screenshot of the aggregate cost view of source level performance](pix_shader_explorer_source_cost_aggregate.png)

When **Callstacks** mode is selected, source costs are displayed relative to their callstack. This provides insight to source costs relative to the context of their execution. In this mode, the **Performance** panel display source code in a Caller/Callee layout that enables navigating the callstacks by clicking the linked source code.

![Screenshot of the source costs displayed relative to their callstack](pix_shader_explorer_source_cost_callstacks.png)

When **VALU-only** mode is selected, source costs are only shown for VALU instructions. This provides the option to focus on source code that contributes to VALU usage.

### Instruction cost data is available but does not match

In order to use runtime instruction cost data, the hash of the shader that the cost data originated from must match the hash of the shader compiled to produce the Shader Explorer data. If the hashes do not match you will see the following message.

![Screenshot of message displaying that instruction cost data is available but does not match the compiled shader for this revision.](pix_shader_explorer_mismatch_hash.png)

To resolve this mismatch, you must compile in Shader Explorer with the compiler that matches the runtime instruction cost data. Click the link to locate the matching compiler. The compiler version required is displayed in the Open Folder dialog. Typically the compiler will be from a GDK install (C:\Program Files (x86)\Microsoft GDK\<version>\GXDK\bin\<platform>). Once the compiler is located, the path will be populated in the **Compiler Options** tab in the **Source** view and the shader will be recompiled with the matching compiler.

### Instruction cost data is available but source has been modified

In order to use source-level runtime instruction cost data, the source files must match the original compilation. Once source files have been modified, source-level performance visualizations will be hidden and you will see the following message.

![Screenshot of message displaying that instruction cost data is available but the source files have been modified, which invalidates source-level cost data.](pix_shader_explorer_mismatch_source.png)

To resolve this, [import the project](#PixShaderExplorerImport) into a GPU Capture, re-run [Shader Trace](#PixShaderExplorerShaderTrace), and export the trace into your Shader Explorer project as a new revision with updated runtime instruction cost data.

<a id="PixShaderExplorerImport"></a>

## Import a shader back into a GPU capture

A Shader Explorer project revision can be imported into a GPU Capture from the **Pipeline** view in a GPU Capture. Navigate to the shader of interest and click the **Import from Project** button under the Shader Explorer section in the **Commands** panel in the **Pipeline** view.

![Screenshot showing the location of the import from project button under the shader explorer section of the commands panel.](pix_gpu_shader_view.png)

Then select the Shader Explorer project to import from (must be open in PIX) and which revision to import. Importing requires the shader sources to match between the Shader Explorer revision and the GPU Capture.

![Screenshot of the dialog for importing a shader, showing the project selection and revision selection drop-down boxes.](pix_gpu_shader_view_import_shader_explorer.png)

Once a shader has been imported into a GPU Capture, the change can be applied via Edit-and-Continue, which patches the shader into the playback. Once the edit is applied, new runtime instruction cost data can be generated with [Shader Trace](#PixShaderExplorerShaderTrace) to export back into the Shader Explorer project for further analysis.

![Screenshot of the edit button to apply the imported shader change.](pix_gpu_edit_apply.png)

## How Tos

### Identify the max register pressure

Use the **Go to Max** buttons in the **Options** panel in the **Block Disassembly** view to go to the single point of max pressure.

![Screenshot of the block disassembly options menu showing the go to max cost, max SGPRs, and max VGPRs options.](pix_shader_explorer_disasm_actions.png)

Use the **Block Graph** view to navigate the shader blocks as a graph. Zoom out to see blocks sized and colored by their register pressure. The blocks with the highest pressure will be the largest and darkest in color.

### Identify reduced rate instructions

Use the **Instruction Colors** toggle in the **Options** panel in the **Block Disassembly** view to configure the color mode. See [Instruction Colors](#PixShaderExplorerInstructionColors) for more details.

### Identify registers to target for pressure reduction

Use the [Register Lifetimes](#PixShaderExplorerRegisterLifetimes) visualization to understand register allocations and lifetimes. Registers that do not fully span a block, using the formula (!LiveIn OR !Live Out) AND IsRead, are potential registers to target for reducing register pressure. These registers are given a distinct color to quickly identify them.

![Screenshot of the register lifetimes visualization, showing two different colors to distinguish between registers that span a block and those that do not.](pix_shader_explorer_register_lifetimes_optimize.png)

### Hide visualizations to save screen space

Use the **Visualization Placement** toggles in the **Options** panel in the **Block Disassembly** view to move or hide the visualizations.

![Screenshot of the Visualizations menu option in the block disassembly view.](pix_shader_explorer_disasm_visualizations.png)