---
author: M-Stahl
title: "DirectStorage Shuffle Formats"
description: "Provides descriptions of the shuffle formats available for Xbox DirectStorage."
kindex: DirectStorage - Shuffling BCn content for additional compression
ms.author: dannych
ms.topic: article
edited: 05/13/2024
ms.date: '08/01/2022'
permissioned-type: private
---

# DirectStorage Shuffle Formats

Starting with the March 2024 GDK there are several additional options for the swizzle mode parameter in the Xbox DirectStorage API.  These options are designed to provide additional compressed size savings when used in conjunction with BCPACK or ZLib based compression.

Each of these shuffle formats describes a rearrangement of data when stored on disk that can yield improvements in compressed size with used with the intended BCn format.  The swizzle mode option in DirectStorage rearranges the data as it writes it out to memory to prepare it for a final fixup.  A compute shader performs a final fixup of data to restore the correct ordering of bytes.

The reference code provided below demonstrates how to prepare the on disk format of the data.  An example shader that can perform the final 'fixup' of the data can be made available on request. Please contact your Microsoft representative if you would like a copy of these shaders.

> [!NOTE]
> Although the functionality described below will work with any data which meets the alignment requirements, they are intended for, and are most effective, when paired with offline swizzled content.

## Contents

* [DSTORAGE_SWIZZLE_MODE_4K_4K_8K](#DSTORAGE_SWIZZLE_MODE_4K_4K_8K)
* [DSTORAGE_SWIZZLE_MODE_4K_12K_4K_4K_8K](#DSTORAGE_SWIZZLE_MODE_4K_12K_4K_4K_8K)
* [DSTORAGE_SWIZZLE_MODE_4K_4K_24K](#DSTORAGE_SWIZZLE_MODE_4K_4K_24K)
* [DSTORAGE_SWIZZLE_MODE_4K_12K_4K_12K](#DSTORAGE_SWIZZLE_MODE_4K_12K_4K_12K)

<a id="DSTORAGE_SWIZZLE_MODE_4K_4K_8K"></a>

## DSTORAGE_SWIZZLE_MODE_4K_4K_8K

This mode is intended for use with BC1 encoded content.  The size of the uncompressed content must be a multiple of 16KB.  This mode assumes the source data is grouped by stream (i.e. endpoints and indexes) which improves compressibility.  The source data must also be compressed using either Zlib or BCPack.  When DSTORAGE_SWIZZLE_MODE_4K_4K_8K is supplied for the DSTORAGE_REQUEST_OPTIONS::SwizzleMode option DirectStorage will rearrange the uncompressed in memory contents into interleaved groups of 16KB in size drawing from corresponding data in the grouped content.  Each 16KB group contains all of the data for the orignal BC1 content though still grouped.  The original content can be fully reconstructed in-place from the 16KB group with a compute shader.

![Diagram of the DSTORAGE_SWIZZLE_MODE_4K_4K_8K transforms](DSTORAGE_SWIZZLE_MODE_4K_4K_8K.png)

```C++
// This algorithm will rearrange a source buffer into the disk layout that works 
// with the DSTORAGE_SWIZZLE_MODE_4K_4K_8K swizzle mode.  The comments refer
// to an assumption that the source buffer is BC1 formatted data.
auto shuffle_224 = [](uint8_t* dest, const uint8_t* src, size_t size) {
    uint8_t* d1 = dest;            // e0
    uint8_t* d2 = dest + size / 4; // e1
    uint8_t* d3 = dest + size / 2; // indexes

    do {
        *d1++ = *src++; *d1++ = *src++; // e0 (2B)
        *d2++ = *src++; *d2++ = *src++; // e1 (2B)
        *d3++ = *src++; *d3++ = *src++; // ind (4B)
        *d3++ = *src++; *d3++ = *src++;
    } while (size -= 8);
};
```

<a id="DSTORAGE_SWIZZLE_MODE_4K_12K_4K_4K_8K"></a>

## DSTORAGE_SWIZZLE_MODE_4K_12K_4K_4K_8K

This mode is intended for use with BC3 encoded content.  The size of the uncompressed content must be a multiple of 32KB.  This mode assumes the source data is grouped by stream (i.e. endpoints and indexes) which improves compressibility.  The source data must also be compressed using either Zlib or BCPack.  When DSTORAGE_SWIZZLE_MODE_4K_12K_4K_4K_8K is supplied for the DSTORAGE_REQUEST_OPTIONS::SwizzleMode option DirectStorage will rearrange the uncompressed in memory contents into interleaved groups of 32KB in size drawing from corresponding data in the grouped content.  Each 32KB group contains all of the data for the orignal BC3 content though still grouped.  The original content can be fully reconstructed in-place from the 32KB group with a compute shader.

![Diagram of the DSTORAGE_SWIZZLE_MODE_4K_12K_4K_4K_8K transforms](DSTORAGE_SWIZZLE_MODE_4K_12K_4K_4K_8K.png)

```C++
// This algorithm will rearrange a source buffer into the disk layout that works 
// with the DSTORAGE_SWIZZLE_MODE_4K_12K_4K_4K_8K swizzle mode.  The comments refer
// to an assumption that the source buffer is BC3 formatted data.
//
// NOTE: A0/A1 are interleaved 2K/2K in each 4KB range of that stream
auto shuffle_26_224 = [](uint8_t* dest, const uint8_t* src, size_t size) {
    uint8_t* d1 = dest, *d2 = dest + 2048;      // a0, a1 interleaved 2k/2k
    uint8_t* d3 = dest + size / 8;              // aind
    uint8_t* d4 = dest + size / 2;              // e0
    uint8_t *d5 = dest + size / 2 + size / 8;   // e1
    uint8_t* d6 = dest + size / 2 + size / 4;   // eind

    do {
        *d1++ = *src++;                                 // a0 (1B)
        *d2++ = *src++;                                 // a1 (1B)
        *d3++ = *src++; *d3++ = *src++; *d3++ = *src++; // aind (6B)
        *d3++ = *src++; *d3++ = *src++; *d3++ = *src++;
        *d4++ = *src++; *d4++ = *src++;                 // e0 (2B)
        *d5++ = *src++; *d5++ = *src++;                 // e1 (2B)
        *d6++ = *src++; *d6++ = *src++;                 // eind (4B)
        *d6++ = *src++; *d6++ = *src++;

        // every 2K tiles, we need to advance the interleave
        if ((size-16) % (2048*16) == 0)
        {
            d1 += 2048;
            d2 += 2048;
        }
    } while (size -= 16);
};
```

<a id="DSTORAGE_SWIZZLE_MODE_4K_4K_24K"></a>

## DSTORAGE_SWIZZLE_MODE_4K_4K_24K

This mode is intended for use with BC4 encoded content.  The size of the uncompressed content must be a multiple of 32KB.  This mode assumes the source data is grouped by stream (i.e. endpoints and indexes) which improves compressibility.  The source data must also be compressed using either Zlib or BCPack.  When DSTORAGE_SWIZZLE_MODE_4K_4K_24K is supplied for the DSTORAGE_REQUEST_OPTIONS::SwizzleMode option DirectStorage will rearrange the uncompressed in memory contents into interleaved groups of 32KB in size drawing from corresponding data in the grouped content.  Each 32KB group contains all of the data for the orignal BC4 content though still grouped.  The original content can be fully reconstructed in-place from the 32KB group with a compute shader.

![Diagram of the DSTORAGE_SWIZZLE_MODE_4K_4K_24K transforms](DSTORAGE_SWIZZLE_MODE_4K_4K_24K.png)

```C++
// This algorithm will rearrange a source buffer into the disk layout that works 
// with the DSTORAGE_SWIZZLE_MODE_4K_4K_24K swizzle mode.  The comments refer
// to an assumption that the source buffer is BC4 formatted data.
auto shuffle_116 = [](uint8_t* dest, const uint8_t* src, size_t size) {
    uint8_t* d1 = dest, *d2 = dest + size / 8;          // r0, r1
    uint8_t* d3 = dest + size / 4;                      // ind

    do {
        *d1++ = *src++;                                 // r0 (1B)
        *d2++ = *src++;                                 // r1 (1B)
        *d3++ = *src++; *d3++ = *src++; *d3++ = *src++; // ind (6B)
        *d3++ = *src++; *d3++ = *src++; *d3++ = *src++;
    } while (size -= 8);
};
```

<a id="DSTORAGE_SWIZZLE_MODE_4K_12K_4K_12K"></a>

## DSTORAGE_SWIZZLE_MODE_4K_12K_4K_12K

This mode is intended for use with BC5 encoded content.  The size of the uncompressed content must be a multiple of 32KB.  This mode assumes the source data is grouped by stream (i.e. endpoints and indexes) which improves compressibility.  The source data must also be compressed using either Zlib or BCPack.  When DSTORAGE_SWIZZLE_MODE_4K_12K_4K_12K is supplied for the DSTORAGE_REQUEST_OPTIONS::SwizzleMode option DirectStorage will rearrange the uncompressed in memory contents into interleaved groups of 32KB in size drawing from corresponding data in the grouped content.  Each 32KB group contains all of the data for the orignal BC5 content though still grouped.  The original content can be fully reconstructed in-place from the 32KB group with a compute shader.

![Diagram of the DSTORAGE_SWIZZLE_MODE_4K_12K_4K_12K transforms](DSTORAGE_SWIZZLE_MODE_4K_12K_4K_12K.png)

```C++
// This algorithm will rearrange a source buffer into the disk layout that works 
// with the DSTORAGE_SWIZZLE_MODE_4K_12K_4K_12K swizzle mode.  The comments refer
// to an assumption that the source buffer is BC5 formatted data.
//
// NOTE: R0/R1 and G0/G1 are interleaved 2K/2K in each 4KB range of those streams
auto shuffle_26_26 = [](uint8_t* dest, const uint8_t* src, size_t size) {
    uint8_t* d1 = dest, *d2 = dest + 2048;                       // r0, r1 interleaved 2K/2K
    uint8_t* d3 = dest + size / 8;                               // rind
    uint8_t* d4 = dest + size / 2, *d5 = dest + size / 2 + 2048; // g0, g1 interleaved 2K/2K
    uint8_t* d6 = dest + size / 2 + size / 8;                    // gind

    do {
        *d1++ = *src++;                                 // r0 (1B)
        *d2++ = *src++;                                 // r1 (1B)
        *d3++ = *src++; *d3++ = *src++; *d3++ = *src++; // rind (6B)
        *d3++ = *src++; *d3++ = *src++; *d3++ = *src++;
        *d4++ = *src++;                                 // g0 (1B)
        *d5++ = *src++;                                 // g1 (1B)
        *d6++ = *src++; *d6++ = *src++; *d6++ = *src++; // gind (6B)
        *d6++ = *src++; *d6++ = *src++; *d6++ = *src++;

        // every 2K tiles, we need to advance the interleave
        if ((size - 16) % (2048 * 16) == 0)
        {
            d1 += 2048;
            d2 += 2048;
            d4 += 2048;
            d5 += 2048;
        }
    } while (size -= 16);
};
```

## See also

[DirectStorage](../gdk-dev\console-dev\overviews\file-system/storage.md)

[DirectStorage Usage and Internal Details](../gdk-dev\console-dev\overviews\file-system/storage.md)

[Analyzing DirectStorage performance](../tools\tools-console\pix/pix-directstorage.md)

[GDK samples list](../gdk-dev\development-downloads/gdk-samples-list.md)



