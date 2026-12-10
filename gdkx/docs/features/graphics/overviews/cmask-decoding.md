---
author: sdgmiller
title: "Cmask decoding"
description: "Provides in-depth guidance on how to decode Cmask surface. Gives description of Cmask encoding modes that can be chosen by the hardware."
kindex:
- CMask, Decoding
- Decoding
- Tiling
- 8x8
ms.author: pamartis
ms.topic: article
edited: 05/13/2024
ms.date: '08/01/2022'
permissioned-type: private
---

# Cmask decoding

Cmask is a surface that stores meta data for every block of size 8x8 pixels (Cmask tile) in the associated color buffer.
The meta data is the essential part of Fast Clear mechanism, but not limited to it. Fast Clear is a method of skipping
Clear operation on those regions of a color buffer that are going to be overwritten by rendering. This method consists
of three steps. The first step requires Cmask surface to be initialized so that every piece of meta data tracks the
associated 8x8 tile in the color buffer as cleared. The second step issues any sequence of draw operations that update
the color buffer configured to use this Cmask. Color Block (CB) at the same time updates Cmask surface with information
about touched regions of the color buffer. When rendering is finished, all regions that remained untouched are cleared (aka Fast Clear
Eliminate operation). That usually happens while the color buffer transitions from writeable to readable state.

In many scenarios it is advantageous to know what 8x8 tiles (or even what sub-tiles) of the color buffer were touched by
rendering. In order to do this, knowing how to decode Cmask surface is necessary.

<a name="cmask-nibble"/>

![Cmask element is a 4-bit value (aka "nibble") that encodes information per Cmask tile.](cmask-decoding-cmask-nibble.png)

**Figure 1:** *Cmask element is a 4-bit value (aka "nibble") that encodes information per Cmask tile.*


Decoding usually requires two steps. The first one is extracting the Cmask nibble ([figure 1](#cmask-nibble)) that
corresponds to supplied Cmask tile coordinates. That can be done by `GetCMask` helper function from *MiniEngines*'s
**ColorDecompressUtility.hlsli**. 

<a name="cmask-nibble-modes"/>

![Possible variants of interpreting Cmask nibble](cmask-decoding-cmask-nibble-modes.png)

**Figure 2:** *Possible variants of interpreting Cmask nibble ([figure 1](#cmask-nibble)). (1) - every Cmask
bit encodes whether the sub-tile (within a 8x8 Cmask tile) corresponding to this bit was touched by rendering (bit is set)
or remains fast-cleared (the bit is not set). This variant is used for non-MSAA color buffers with enabled Fast Clear and
disabled VRS hint export (available only on Xbox Series X&#124;S). (2) - the variant used for MSAA-enabled color buffers with enabled
Fast Clear and disabled VRS hint export. Two upper bits encode Fast Clear information similarly to (1). Due to only two bits
available for Fast Clear, there could be only two sub-tiles within a Cmask tile. Lower two bits encode how many Fmask bitplanes are
required to encode FMask pointers for the given 8x8 tile. The number of bitplanes is limited by log2 of the number of samples in
chosen MSAA mode. (3) - is similar to (2), but two upper two bits are set to **1** because this mode is for MSAA
color buffers with disabled Fast Clear. (4) - is for MSAA color buffers where Fast Clear bits are repurposed to
store exported VRS rate hint (Xbox Series X&#124;S only), but lower bits similarly to (2) and (3) encode the number of Fmask
bitplanes for the entire Cmask tile. (5) - is similar to (4), but used with non-MSAA color buffers, so lower two bits are not used.*

As soon as Cmask nibble is retrieved, the second step needs to interpret the meaning of all four bits. That depends on
several factors such as whether or not the corresponding color buffer has MSAA enabled, what is the bit depth of the color
format, micro-tiling mode (on Xbox One and Xbox Series X&#124;S) or swizzling mode (Xbox Series X&#124;S) of the color buffer, whether VRS hint is
exported (Xbox Series X&#124;S). [Figure 2](#cmask-nibble-modes) shows five variants of encoding schemes depending on how
Color Block (CB) was configured during rendering. If it was configured to use Fast Clear, then every Cmask nibble encodes
what sub-tiles within the corresponding Cmask tile were touched. For surfaces w/ and w/o MSAA encodings are slightly different
(variants (**1**) and (**2**)) because only two bits are available to track states of sub-tiles in the 8x8 tile.

[Figure 3](#non-msaa-cmask) demonstrates possible configurations of sub-tiles within a Cmask tile and mappings between bits
of a Cmask nibble and sub-tiles within the Cmask tile corresponding to this nibble. Those configurations could be used with non-MSAA color buffers.

<a name="non-msaa-cmask"/>

![Possible variants of placing sub-tiles within a Cmask tile (8x8 pixels) for non-MSAA color buffers (and with VRS hint export disabled on Xbox Series X&#124;S).](cmask-decoding-cmask-subtiles-non-msaa.png)  

**Figure 3:** *Possible variants of placing sub-tiles within a Cmask tile (8x8 pixels) for non-MSAA color buffers
(and with VRS hint export disabled on Xbox Series X&#124;S). Note that different sub-tiles correspond to different bits of Cmask
nibble ([figure 1](#cmask-nibble)). From left to right: **CM0** -- four sub-tiles of size 8x2 pixels each arranged into 1x4 grid,
**CM1** -- four sub-tiles of size 2x8 pixels each arranged into 4x1 grid,  **CM2** -- four sub-tiles of size 4x4 pixels each
arranged into 2x2 grid, **C3** -- four sub-tiles of size 4x4 pixels each arranged into 2x2 grid (note the different order
comparing to **CM2**, bottom-left tile corresponds to a bit at position **1**)*

The arrangement of sub-tiles Cmask tiles could be determined from bit depth of the color format and tiling / swizzling mode of
the color buffer. Those dependencies are summarized in [table 1](#scarlett-cmask-modes) for Xbox Series X&#124;S and in
[table 2](#scorpio-durpio-cmask-modes) for Xbox One and Xbox Series X&#124;S.

<a name="scarlett-cmask-modes"/>

|Color Format Bpp / Swizzling Mode |`SW_*_D`|`SW_*_R`|`SW_*_S`|`SW_*_Z`
|:--------------------------------:|:------:|:------:|:------:|:------:
|                          8-bit   |  CM0   |   CM0  |   CM0  |  CM2
|                         16-bit   |  CM0   |   CM0  |   CM0  |  CM2
|                         32-bit   |  CM2   |   CM2  |   CM3  |  CM2
|                         64-bit   |  CM0   |   CM0  |   CM2  |  CM2
|                        128-bit   |  CM3   |   CM2  |   CM3  |  CM2

**Table 1:** *The dependency between color format bit depth, swizzling mode and Cmask sub-tile placement modes
(see [figure 3](#non-msaa-cmask)) for non-MSAA color buffers on Xbox Series X&#124;S. Swizzling modes are defined by `XG_SWIZZLE_MODE` in XG library.*

<a name="scorpio-durpio-cmask-modes"/>

|Color Format Bpp / Micro Tiling Mode  |  `THIN`  |`DISPLAY`|`ROTATED`
|:------------------------------------:|:--------:|:-------:|:-------:
|                          8-bit       |   CM2    |   CM0   |   CM1
|                         16-bit       |   CM2    |   CM0   |   CM1
|                         32-bit       |   CM2    |   CM0   |   CM1
|                         64-bit       |   CM2    |   CM0   |   CM2

**Table 2:** *The dependency between color format bit depth, micro-tiling mode and Cmask sub-tile placement modes
(see [figure 3](#non-msaa-cmask)) for non-MSAA color buffers on Xbox One and Xbox Series X&#124;S. Micro-tiling modes correspond to postfixes of `XG_TILE_MODE`
in XG library. For example, `XG_TILE_MODE_*_THIN` tile modes use `THIN` micro-tiling. `ROTATED` micro-tiling is not in use, but shown in
this table for completeness.*

Variants of placing sub-tiles within a Cmask tile for MSAA-enabled color buffers are shown in [figure 4](#msaa-cmask). On Xbox Series X&#124;S, *CMM1*
is the only possible option despite the bit width of underlying color format and swizzling mode (it is always `SW_*_R` when MSAA is on).
On Xbox One and Xbox Series X&#124;S both variants are possible, but *CMM0* is only used with `ROTATED` micro-tiling and color formats with bit width less than 64 bits
per pixel. Given that driver doesn't use `ROTATED` micro-tiling, this layout is very unlikely to encounter.

<a name="msaa-cmask"/>

![Possible variants of sub-tile placement within a Cmask tile (8x8 pixels) for MSAA-enabled color buffers.](cmask-decoding-cmask-subtiles-msaa.png)

**Figure 4:** *Possible variants of sub-tile placement within a Cmask tile (8x8 pixels) for MSAA-enabled color buffers. **CMM0** -- two
sub-tiles of 4x8 pixels, **CMM1** -- two sub-tiles of 8x4 pixels.*

The next two pages contain the body of `PSOverlay` shader from [**CMaskDecode**](gdk-samples-list.md#graphics) sample that interprets Cmask nibble.

```c
[RootSignature(FullScreenQuadRS)]
float4 PSOverlay(Interpolators In) : SV_TARGET0
{
    const float4 vRed = float4( 1.0f, 0.0f, 0.0f, 0.5f );
    const float4 vGreen = float4( 0.0f, 1.0f, 0.0f, 0.5f );

    uint2 ScreenPosition = uint2(In.Position.xy);

    // Cmask tile size is always 8x8;
    uint2 CmaskTileCoord = ScreenPosition >> 3;

    // Fetch Cmask value that is has 4 bits
    uint CmaskNibble = g_texThumb[CmaskTileCoord];

#if g_bSubTile

    // Compute coordinates of 2x2 quad within Cmask 8x8 tile
    uint2 QuadLocalCoord = uint2(
        __XB_UBFE(2u, 1u, ScreenPosition.x),
        __XB_UBFE(2u, 1u, ScreenPosition.y)
    );

    /** Based on the layout mode of Cmask sub-tiles and coordinates of the current quad
     *  within Cmask 8x8 tile, determine the position of the bit within a Cmask nibble
     *  that indicates whether the sub-tile covering current quad was touched by
     *  rendering or not
     */
     uint SubTileBitPos = 0;

    if (SubTileLayoutMode == 0)
    {
        /** 2x2 mode.
         *  4x4 pixel tiles correspond to the following bits:
         *      +---+---+
         *      | 0 | 1 |
         *      +---+---+
         *      | 2 | 3 |
         *      +---+---+
         */
        SubTileBitPos = (QuadLocalCoord.x >> 1u) | (QuadLocalCoord.y & 0x2);
    }
    else if (SubTileLayoutMode == 1)
    {
        /** 2x2 rotated mode (Xbox Series X|S only).
         *  4x4 tiles correspond to the following bits:
         *      +---+---+
         *      | 0 | 2 |
         *      +---+---+
         *      | 1 | 3 |
         *      +---+---+
         */
        SubTileBitPos = (QuadLocalCoord.y >> 1u) | (QuadLocalCoord.x & 0x2);
    }
    else if (SubTileLayoutMode == 2)
    {
        /** 4x1 mode (Xbox One only).
         *  2x8 tiles correspond to the following bits:
         *      +-+-+-+-+
         *      | | | | |
         *      |0|1|2|3|
         *      | | | | |
         *      +-+-+-+-+
         */
        SubTileBitPos = QuadLocalCoord.x;
    }
    else if (SubTileLayoutMode == 3)
    {
        /** 1x4 mode.
         *  8x2 tiles correspond to the following bits:
         *      +---0---+
         *      +---1---+
         *      +---2---+
         *      +---3---+
         */
        SubTileBitPos = QuadLocalCoord.y;
    }
    else if (SubTileLayoutMode == 4)
    {
        /** 2x1 mode (Xbox One only, MSAA only).
         *  4x8 tiles correspond to the following bits:
         *      +---+---+
         *      |   |   |
         *      | 0 | 1 |
         *      |   |   |
         *      +---+---+
         */
        SubTileBitPos = 2u + (QuadLocalCoord.x >> 1u);
    }
    else if (SubTileLayoutMode == 5)
    {
        /** 1x2 mode (MSAA only).
         *  8x4 tiles correspond to the following bits:
         *      +-------+
         *      +   0   +
         *      +-------+
         *      +   1   +
         *      +-------+
         */
        SubTileBitPos = 2u + (QuadLocalCoord.y >> 1u);
    }
    return __XB_UBFE(1u, SubTileBitPos, CmaskNibble) != 0 ? vRed : vGreen;
#else
    /** Layout modes 4 and 5 are only set when Msaa is enabled.
     *  That means only upper 2 bits out of 4 are valid
     */
    if (SubTileLayoutMode >= 4)
        return (CmaskNibble & 0xc) != 0 ? vRed : vGreen;
    else
        return (CmaskNibble & 0xf) != 0 ? vRed : vGreen;
#endif
}
```

## See also

[Overview of graphics](graphics.md)
