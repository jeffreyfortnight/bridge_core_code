// Copyright (C) Microsoft Corporation.  All Rights Reserved.

#ifndef __XFrontPanelDisplay_h__
#define __XFrontPanelDisplay_h__

#pragma once

#if !defined(__cplusplus)
#error C++11 required
#endif

#include <winnt.h>

/// <summary>
/// Flags used to query the state of the front panel buttons  
/// </summary>
enum class XFrontPanelButton : uint32_t
{
    None = 0x0,
    Button1 = 0x1,
    Button2 = 0x2,
    Button3 = 0x4,
    Button4 = 0x8,
    Button5 = 0x10,
    DPadLeft = 0x20,
    DPadRight = 0x40,
    DPadUp = 0x80,
    DPadDown = 0x100,
    DPadSelect = 0x200,
};

DEFINE_ENUM_FLAG_OPERATORS(XFrontPanelButton);

/// <summary>
/// Flags used to query and set the state of the front panel lights 
/// </summary>
enum class XFrontPanelLight : uint32_t
{
    None = 0x0,
    Light1 = 0x1,
    Light2 = 0x2,
    Light3 = 0x4,
    Light4 = 0x8,
    Light5 = 0x10,
};

DEFINE_ENUM_FLAG_OPERATORS(XFrontPanelLight);

/// <summary>
/// Get the state of the front panel buttons.
/// </summary>
/// <param name='buttons'>Pointer to a value indicating the current state of the
/// front panel buttons.</param>
/// <seealso cref='XFrontPanelButton' />
STDAPI XFrontPanelGetButtonStates(
    _Out_ XFrontPanelButton* buttons
);

/// <summary>
/// Get the state of the front panel lights.
/// </summary>
/// <param name='lights'>Pointer to a value indicating the current state of the
/// front panel lights.</param>
/// <seealso cref='XFrontPanelLight' />
STDAPI XFrontPanelGetLightStates(
    _Out_ XFrontPanelLight* lights
);

/// <summary>
/// Set the state of the front panel lights.
/// </summary>
/// <param name='lights'>Value indicating the new state of the front panel
/// lights. Pass one or more values from XFrontPanelLight or�d together to
/// indicate the new light settings.</param>
/// <seealso cref='XFrontPanelLight' />
STDAPI XFrontPanelSetLightStates(
    _In_ XFrontPanelLight lights
);

/// <summary>
/// Gets the height and width of the front panel display screen, in pixels.
/// For current devkits this is always 256 x 64 pixels.
/// </summary>
/// <param name='height'>Pointer to a value indicating the height of the front
/// panel display screen, in pixels.</param>
/// <seealso cref='XFrontPanelScreenDimensions' />
/// <seealso cref='XFrontPanelGetScreenPixelFormat' />
/// <seealso cref='XFrontPanelPresentBuffer' />
STDAPI XFrontPanelGetScreenDimensions(
    _Out_ uint32_t* height,
    _Out_ uint32_t* width
);

/// <summary>
/// Gets the resource format to use for the buffer used to render front panel
/// display. The pixel format returned by method is DXGI_FORMAT_R8_UNORM.
/// However, the display supports 4 bits per pixel, and therefore throws away
/// the lower four bits.
/// </summary>
/// <param name='pixelFormat'>Pointer to a value indicating the screen pixel
/// format.</param>
/// <seealso cref='DXGI_FORMAT' />
/// <seealso cref='XFrontPanelGetScreenHeight' />
/// <seealso cref='XFrontPanelGetScreenWidth' />
/// <seealso cref='XFrontPanelPresentBuffer' />
STDAPI XFrontPanelGetScreenPixelFormat(
    _Out_ DXGI_FORMAT* pixelFormat
);

/// <summary>
/// Sets the name of this panel
/// </summary>
/// <param name='displayName'>The name to display</param>
STDAPI XFrontPanelSetDisplayName(
    _In_ const char * displayName
);

/// <summary>
/// Renders the contents of the given buffer to the front panel display screen.
/// This API only needs to be called when there are changes; there is no need to
/// call it on every frame, except in the case of animation.
/// </summary>
/// <param name='bufferSize'>Size of the buffer, in bytes.</param>
/// <param name='buffer'>Pointer to an array of pixels to render to the screen.
/// </param>
/// <seealso cref='XFrontPanelGetScreenPixelFormat' />
/// <seealso cref='XFrontPanelGetScreenHeight' />
/// <seealso cref='XFrontPanelGetScreenWidth' />
STDAPI XFrontPanelPresentBuffer(
    _In_ uint32_t bufferSize,
    _In_reads_(bufferSize) const uint8_t* buffer
);

/// <summary>
/// Returns true if this devkit has a front panel display
/// </summary>
STDAPI_(bool) XFrontPanelIsSupported();

#endif
