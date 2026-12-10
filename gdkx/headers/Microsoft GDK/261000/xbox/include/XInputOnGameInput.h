// Copyright (c) Microsoft Corporation.  All rights reserved.

#ifndef __xinputongameinput_h__
#define __xinputongameinput_h__

#ifdef __cplusplus

#include <atomic>
#include <cassert>
#include <intsafe.h>
#include <math.h>
#include <GameInput.h>

#if (__cplusplus < 201703L) && (!defined(_MSVC_LANG) || (_MSVC_LANG < 201703L))
#error This header requires C++17
#endif

namespace XInputOnGameInput
{
    // API declaration

    constexpr BYTE XUSER_MAX_COUNT = 8;
    constexpr BYTE XUSER_INDEX_ANY = BYTE_MAX;

    constexpr SHORT XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE  = 7864;
    constexpr SHORT XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE = 7864;
    constexpr BYTE XINPUT_GAMEPAD_TRIGGER_THRESHOLD     = 30;

    constexpr WORD XINPUT_GAMEPAD_DPAD_UP        = 0x0001U;
    constexpr WORD XINPUT_GAMEPAD_DPAD_DOWN      = 0x0002U;
    constexpr WORD XINPUT_GAMEPAD_DPAD_LEFT      = 0x0004U;
    constexpr WORD XINPUT_GAMEPAD_DPAD_RIGHT     = 0x0008U;
    constexpr WORD XINPUT_GAMEPAD_MENU           = 0x0010U;
    constexpr WORD XINPUT_GAMEPAD_START          = XINPUT_GAMEPAD_MENU;
    constexpr WORD XINPUT_GAMEPAD_VIEW           = 0x0020U;
    constexpr WORD XINPUT_GAMEPAD_BACK           = XINPUT_GAMEPAD_VIEW;
    constexpr WORD XINPUT_GAMEPAD_LEFT_THUMB     = 0x0040U;
    constexpr WORD XINPUT_GAMEPAD_RIGHT_THUMB    = 0x0080U;
    constexpr WORD XINPUT_GAMEPAD_LEFT_SHOULDER  = 0x0100U;
    constexpr WORD XINPUT_GAMEPAD_RIGHT_SHOULDER = 0x0200U;
    constexpr WORD XINPUT_GAMEPAD_A              = 0x1000U;
    constexpr WORD XINPUT_GAMEPAD_B              = 0x2000U;
    constexpr WORD XINPUT_GAMEPAD_X              = 0x4000U;
    constexpr WORD XINPUT_GAMEPAD_Y              = 0x8000U;

    constexpr DWORD XINPUT_FLAG_GAMEPAD = 0x00000001U;

    constexpr BYTE XINPUT_DEVTYPE_GAMEPAD = 1;

    constexpr BYTE XINPUT_DEVSUBTYPE_UNKNOWN          = 0;
    constexpr BYTE XINPUT_DEVSUBTYPE_GAMEPAD          = 1;
    constexpr BYTE XINPUT_DEVSUBTYPE_WHEEL            = 2;
    constexpr BYTE XINPUT_DEVSUBTYPE_ARCADE_STICK     = 3;
    constexpr BYTE XINPUT_DEVSUBTYPE_FLIGHT_STICK     = 4;
    constexpr BYTE XINPUT_DEVSUBTYPE_DANCE_PAD        = 5;
    constexpr BYTE XINPUT_DEVSUBTYPE_GUITAR           = 6;
    constexpr BYTE XINPUT_DEVSUBTYPE_GUITAR_ALTERNATE = 7;
    constexpr BYTE XINPUT_DEVSUBTYPE_DRUM_KIT         = 8;
    constexpr BYTE XINPUT_DEVSUBTYPE_GUITAR_BASS      = 11;
    constexpr BYTE XINPUT_DEVSUBTYPE_ARCADE_PAD       = 19;

    constexpr WORD XINPUT_CAPS_FFB_SUPPORTED    = 0x0001U;
    constexpr WORD XINPUT_CAPS_WIRELESS         = 0x0002U;
    constexpr WORD XINPUT_CAPS_VOICE_SUPPORTED  = 0x0004U;
    constexpr WORD XINPUT_CAPS_PMD_SUPPORTED    = 0x0008U;
    constexpr WORD XINPUT_CAPS_NO_NAVIGATION    = 0x0010U;
    constexpr WORD XINPUT_CAPS_TRIGGER_FEEDBACK = 0x0020U;
    constexpr WORD XINPUT_CAPS_INPUT_SYNC       = 0x0040U;

    constexpr BYTE BATTERY_DEVTYPE_GAMEPAD = 0;
    constexpr BYTE BATTERY_DEVTYPE_HEADSET = 1;

    constexpr BYTE BATTERY_TYPE_DISCONNECTED = 0;
    constexpr BYTE BATTERY_TYPE_WIRED        = 1;
    constexpr BYTE BATTERY_TYPE_ALKALINE     = 2;
    constexpr BYTE BATTERY_TYPE_NIMH         = 3;
    constexpr BYTE BATTERY_TYPE_UNKNOWN      = BYTE_MAX;

    constexpr BYTE BATTERY_LEVEL_EMPTY  = 0;
    constexpr BYTE BATTERY_LEVEL_LOW    = 1;
    constexpr BYTE BATTERY_LEVEL_MEDIUM = 2;
    constexpr BYTE BATTERY_LEVEL_FULL   = 3;

    constexpr WORD VK_PAD_A                = 0x5800U;
    constexpr WORD VK_PAD_B                = 0x5801U;
    constexpr WORD VK_PAD_X                = 0x5802U;
    constexpr WORD VK_PAD_Y                = 0x5803U;
    constexpr WORD VK_PAD_RSHOULDER        = 0x5804U;
    constexpr WORD VK_PAD_LSHOULDER        = 0x5805U;
    constexpr WORD VK_PAD_LTRIGGER         = 0x5806U;
    constexpr WORD VK_PAD_RTRIGGER         = 0x5807U;
    constexpr WORD VK_PAD_DPAD_UP          = 0x5810U;
    constexpr WORD VK_PAD_DPAD_DOWN        = 0x5811U;
    constexpr WORD VK_PAD_DPAD_LEFT        = 0x5812U;
    constexpr WORD VK_PAD_DPAD_RIGHT       = 0x5813U;
    constexpr WORD VK_PAD_MENU             = 0x5814U;
    constexpr WORD VK_PAD_START            = VK_PAD_MENU;
    constexpr WORD VK_PAD_VIEW             = 0x5815U;
    constexpr WORD VK_PAD_BACK             = VK_PAD_VIEW;
    constexpr WORD VK_PAD_LTHUMB_PRESS     = 0x5816U;
    constexpr WORD VK_PAD_RTHUMB_PRESS     = 0x5817U;
    constexpr WORD VK_PAD_LTHUMB_UP        = 0x5820U;
    constexpr WORD VK_PAD_LTHUMB_DOWN      = 0x5821U;
    constexpr WORD VK_PAD_LTHUMB_RIGHT     = 0x5822U;
    constexpr WORD VK_PAD_LTHUMB_LEFT      = 0x5823U;
    constexpr WORD VK_PAD_LTHUMB_UPLEFT    = 0x5824U;
    constexpr WORD VK_PAD_LTHUMB_UPRIGHT   = 0x5825U;
    constexpr WORD VK_PAD_LTHUMB_DOWNRIGHT = 0x5826U;
    constexpr WORD VK_PAD_LTHUMB_DOWNLEFT  = 0x5827U;
    constexpr WORD VK_PAD_RTHUMB_UP        = 0x5830U;
    constexpr WORD VK_PAD_RTHUMB_DOWN      = 0x5831U;
    constexpr WORD VK_PAD_RTHUMB_RIGHT     = 0x5832U;
    constexpr WORD VK_PAD_RTHUMB_LEFT      = 0x5833U;
    constexpr WORD VK_PAD_RTHUMB_UPLEFT    = 0x5834U;
    constexpr WORD VK_PAD_RTHUMB_UPRIGHT   = 0x5835U;
    constexpr WORD VK_PAD_RTHUMB_DOWNRIGHT = 0x5836U;
    constexpr WORD VK_PAD_RTHUMB_DOWNLEFT  = 0x5837U;

    constexpr WORD XINPUT_KEYSTROKE_KEYDOWN = 0x0001U;
    constexpr WORD XINPUT_KEYSTROKE_KEYUP   = 0x0002U;
    constexpr WORD XINPUT_KEYSTROKE_REPEAT  = 0x0004U;

    struct XINPUT_GAMEPAD
    {
        WORD wButtons;
        BYTE bLeftTrigger;
        BYTE bRightTrigger;
        SHORT sThumbLX;
        SHORT sThumbLY;
        SHORT sThumbRX;
        SHORT sThumbRY;
    };

    struct XINPUT_STATE
    {
        DWORD dwPacketNumber;
        XINPUT_GAMEPAD Gamepad;
    };

    struct XINPUT_VIBRATION
    {
        WORD wLeftMotorSpeed;
        WORD wRightMotorSpeed;
    };

    struct XINPUT_VIBRATION_EX
    {
        WORD wLeftMotorSpeed;
        WORD wRightMotorSpeed;
        WORD wLeftTriggerSpeed;
        WORD wRightTriggerSpeed;
    };

    struct XINPUT_CAPABILITIES
    {
        BYTE Type;
        BYTE SubType;
        WORD Flags;
        XINPUT_GAMEPAD Gamepad;
        XINPUT_VIBRATION Vibration;
    };

    struct XINPUT_BATTERY_INFORMATION
    {
        BYTE BatteryType;
        BYTE BatteryLevel;
    };

    struct XINPUT_KEYSTROKE
    {
        WORD VirtualKey;
        WCHAR Unicode;
        WORD Flags;
        BYTE UserIndex;
        BYTE HidCode;
    };

    // These are for compatibility with legacy code that was written against the original C API headers.
    typedef XINPUT_GAMEPAD _XINPUT_GAMEPAD, *PXINPUT_GAMEPAD;
    typedef XINPUT_STATE _XINPUT_STATE, *PXINPUT_STATE;
    typedef XINPUT_VIBRATION _XINPUT_VIBRATION, *PXINPUT_VIBRATION;
    typedef XINPUT_VIBRATION_EX _XINPUT_VIBRATION_EX, *PXINPUT_VIBRATION_EX;
    typedef XINPUT_CAPABILITIES _XINPUT_CAPABILITIES, *PXINPUT_CAPABILITIES;
    typedef XINPUT_BATTERY_INFORMATION _XINPUT_BATTERY_INFORMATION, *PXINPUT_BATTERY_INFORMATION;
    typedef XINPUT_KEYSTROKE _XINPUT_KEYSTROKE, *PXINPUT_KEYSTROKE;

    #ifdef XINPUT_ON_GAMEINPUT_EXPLICIT_INITIALIZATION
    inline HRESULT XInputOnGameInputInitialize() noexcept;
    inline void XInputOnGameInputUninitialize() noexcept;
    #endif

    inline DWORD XInputGetState(
        _In_ DWORD dwUserIndex,
        _Out_ XINPUT_STATE * pState) noexcept;

    inline DWORD XInputGetStateWithToken(
        _In_ DWORD dwUserIndex,
        _In_ UINT64 framePipelineToken,
        _Out_ XINPUT_STATE * pState) noexcept;

    [[deprecated("Consider using XInputSetStateEx, which adds support for trigger vibration.")]]
    inline DWORD XInputSetState(
        _In_ DWORD dwUserIndex,
        _In_ XINPUT_VIBRATION const * pVibration) noexcept;

    inline DWORD XInputSetStateEx(
        _In_ DWORD dwUserIndex,
        _In_ XINPUT_VIBRATION_EX const * pVibration) noexcept;

    inline DWORD XInputGetCapabilities(
        _In_ DWORD dwUserIndex,
        _In_ DWORD dwFlags,
        _Out_ XINPUT_CAPABILITIES * pCapabilities) noexcept;

    #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE
    [[deprecated("GameInput does this automatically when input focus is lost/gained.  Consider #defining XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE to improve performance.")]]
    inline void XInputEnable(
        _In_ BOOL enable) noexcept;
    #endif

    inline DWORD XInputGetBatteryInformation(
        _In_ DWORD dwUserIndex,
        _In_ BYTE devType,
        _Out_ XINPUT_BATTERY_INFORMATION * pBatteryInformation) noexcept;

    #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTGETKEYSTROKE
    inline DWORD XInputGetKeystroke(
        _In_ DWORD dwUserIndex,
        _Reserved_ DWORD dwReserved,
        _Out_ XINPUT_KEYSTROKE * pKeystroke) noexcept;
    #endif

    inline DWORD XInputGetAudioDeviceIds(
        _In_ DWORD dwUserIndex,
        _Out_writes_opt_z_(*pRenderCount) LPWSTR pRenderDeviceId,
        _Inout_opt_ UINT * pRenderCount,
        _Out_writes_opt_z_(*pCaptureCount) LPWSTR pCaptureDeviceId,
        _Inout_opt_ UINT * pCaptureCount) noexcept;

    inline DWORD XInputGetDeviceId(
        _In_ DWORD dwUserIndex,
        _Out_ APP_LOCAL_DEVICE_ID * pDeviceId) noexcept;

    // API Implementation

    namespace Details
    {
        // This class encapsulates storage for a single IGameInputDevice instance.
        class DeviceMapEntry final
        {
            DeviceMapEntry(DeviceMapEntry const &) = delete;
            DeviceMapEntry(DeviceMapEntry &&) = delete;
            DeviceMapEntry & operator=(DeviceMapEntry const &) = delete;
            DeviceMapEntry & operator=(DeviceMapEntry &&) = delete;

            public:

                // This class is an RAII wrapper around a single reference
                // to the IGameInputDevice instance stored in a device map
                // entry.  Access to the entry's data can only be performed
                // through this class, to ensure a reference to the entry
                // is being held for the duration of the accesses.
                class DeviceReference final
                {
                    DeviceReference(DeviceReference const &) = delete;
                    DeviceReference(DeviceReference &&) = delete;
                    DeviceReference & operator=(DeviceReference const &) = delete;
                    DeviceReference & operator=(DeviceReference &&) = delete;

                    public:

                        DeviceReference() noexcept : m_mapEntry(nullptr) { }

                        ~DeviceReference() noexcept
                        {
                            if (m_mapEntry) m_mapEntry->ReleaseReference();
                        }

                        IGameInputDevice * GetDevice() const noexcept
                        {
                            return m_mapEntry->m_device;
                        }

                        IGameInput * GetGameInput() const noexcept
                        {
                            return m_mapEntry->m_gameInput;
                        }

                        #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE

                        XINPUT_VIBRATION_EX GetLastVibration() const noexcept
                        {
                            return m_mapEntry->m_lastVibration;
                        }

                        void SetLastVibration(_In_ XINPUT_VIBRATION_EX const & vibration) noexcept
                        {
                            m_mapEntry->m_lastVibration = { vibration };
                        }

                        #endif   // #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE

                        #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTGETKEYSTROKE

                        uint32_t GetLastKeyState() const noexcept
                        {
                            return m_mapEntry->m_lastKeyState;
                        }

                        void SetLastKeyState(_In_ uint32_t state) noexcept
                        {
                            m_mapEntry->m_lastKeyState = state;
                        }

                        #endif   // #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTGETKEYSTROKE

                    private:

                        DeviceMapEntry * m_mapEntry;

                        friend DeviceMapEntry;
                        DeviceReference(_In_ DeviceMapEntry * mapEntry) noexcept : m_mapEntry(mapEntry) { }
                };

                DeviceMapEntry() noexcept : m_status(c_statusFree) { }

                ~DeviceMapEntry() noexcept
                {
                    // If this assert fires, it means there are other threads calling the
                    // XInput wrapper API functions after the wrapper has been uninitialized.
                    // (I.e. the entry could not be reset due to outstanding references.)
                    assert(m_status == c_statusFree);
                }

                // Assigns an IGameInput device instance to this entry, if it is free.
                bool AssignDevice(
                    _In_ IGameInputDevice * device,
                    _In_ IGameInput * gameInput) noexcept
                {
                    if (m_status == c_statusFree)
                    {
                        device->AddRef();
                        m_device = device;

                        gameInput->AddRef();
                        m_gameInput = gameInput;

                        #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE
                        m_lastVibration.store({ 0, 0, 0, 0 });
                        #endif

                        #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTGETKEYSTROKE
                        m_lastKeyState = 0;
                        #endif

                        m_status = c_statusValid;
                        return true;
                    }

                    return false;
                }

                // Removes the IGameInput device instance to this entry, if it matches
                // the device that's passed in.  If the input parameter is null, then
                // the current device is removed from the entry no matter what it is.
                bool RemoveDevice(_In_opt_ IGameInputDevice * device) noexcept
                {
                    if ((m_status & c_statusValid) && (!device || (device == m_device)))
                    {
                        static_assert((c_statusValid + 1) == c_statusReset);
                        if (m_status++ == c_statusValid)
                        {
                            m_device->Release();
                            m_gameInput->Release();
                            m_status = c_statusFree;
                        }

                        // If this assert fires, it means there are other threads calling the
                        // XInput wrapper API functions after the wrapper has been uninitialized.
                        // (I.e. the entry could not be reset due to outstanding references.)
                        assert(device || (m_status == c_statusFree));

                        return true;
                    }

                    return false;
                }

                // Adds a reference to the entry and returns an RAII wrapper
                // encapsulating that reference, as long as the entry is in
                // the "valid" state. The returned wrapper object is only valid
                // if the "errorCode" parameter receives a value of ERROR_SUCCESS.
                DeviceReference GetDeviceReference(_Out_ DWORD & errorCode) noexcept
                {
                    uintptr_t status = m_status;
                    while (status & c_statusValid)
                    {
                        uintptr_t newStatus = status + c_singleReference;
                        if (m_status.compare_exchange_weak(status, newStatus))
                        {
                            errorCode = ERROR_SUCCESS;
                            return DeviceReference(this);
                        }
                    }

                    errorCode = ERROR_DEVICE_NOT_CONNECTED;
                    return DeviceReference();
                }

            private:

                // The synchronization that enables lock-free access to the DeviceMapEntry
                // structure relies on a combination of a status value and a reference count.
                // The lower two bits of m_status contain the status value, and the remaining
                // bits contain the reference count.  The status value tracks the state of
                // the entry -- "free", "valid", or "reset pending".  The latter state is
                // used for lazy reclamation, to mark an entry that would have been freed by
                // a call to RemoveDevice, but which could not be freed due to outstanding
                // references.  New references cannot be taken on an entry in the "reset"
                // state, and such entries are freed when the final reference is released.
                static constexpr uintptr_t c_statusFree      = 0;
                static constexpr uintptr_t c_statusValid     = 1;
                static constexpr uintptr_t c_statusReset     = 2;
                static constexpr uintptr_t c_singleReference = 4;

                IGameInputDevice * m_device;
                IGameInput * m_gameInput;
                std::atomic_uintptr_t m_status;

                #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE
                struct alignas(8) XINPUT_VIBRATION_EX_ALIGNED final : XINPUT_VIBRATION_EX { };
                static_assert(std::atomic<XINPUT_VIBRATION_EX_ALIGNED>::is_always_lock_free);
                std::atomic<XINPUT_VIBRATION_EX_ALIGNED> m_lastVibration;
                #endif

                #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTGETKEYSTROKE
                uint32_t m_lastKeyState;
                #endif   // #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTGETKEYSTROKE

                void ReleaseReference() noexcept
                {
                    uintptr_t status = m_status;
                    uintptr_t newStatus = status - c_singleReference;

                    while (!m_status.compare_exchange_weak(status, newStatus))
                    {
                        newStatus = status - c_singleReference;
                    }

                    if (newStatus == c_statusReset)
                    {
                        m_device->Release();
                        m_gameInput->Release();
                        m_status = c_statusFree;
                    }
                }
        };

        // This class encapsulates a lookup table that maps XInput
        // "user index" values to IGameInputDevice instances.
        class DeviceMap final
        {
            DeviceMap(DeviceMap const &) = delete;
            DeviceMap(DeviceMap &&) = delete;
            DeviceMap & operator=(DeviceMap const &) = delete;
            DeviceMap & operator=(DeviceMap &&) = delete;

            public:

                DeviceMap() noexcept
                    : m_deviceCallbackToken(GAMEINPUT_INVALID_CALLBACK_TOKEN_VALUE),
                      m_gameInput(nullptr),
                      m_initLock(SRWLOCK_INIT)
                {
                }

                ~DeviceMap() noexcept
                {
                    Uninitialize();
                }

                // Gets an RAII wrapper object that provides ref-counted access
                // to the IGameInputDevice at the specified index, if one exists.
                // The returned wrapper object is only valid if the "errorCode"
                // parameter receives a value of ERROR_SUCCESS.
                DeviceMapEntry::DeviceReference GetDeviceReference(
                    _In_ DWORD deviceIndex,
                    _Out_ DWORD & errorCode) noexcept
                {
                    if (deviceIndex < XUSER_MAX_COUNT)
                    {
                        #ifndef XINPUT_ON_GAMEINPUT_EXPLICIT_INITIALIZATION
                        if (SUCCEEDED(Initialize()))
                        {
                        #endif

                            return m_deviceMap[deviceIndex].GetDeviceReference(errorCode);

                        #ifndef XINPUT_ON_GAMEINPUT_EXPLICIT_INITIALIZATION
                        }
                        else errorCode = ERROR_GEN_FAILURE;
                        #endif
                    }
                    else errorCode = ERROR_BAD_ARGUMENTS;

                    return DeviceMapEntry::DeviceReference();
                }

            #ifndef XINPUT_ON_GAMEINPUT_EXPLICIT_INITIALIZATION
            private:
            #endif

                // This ensures that GameInput has been initialized and that a device
                // callback has been registered for device connect/disconnect events.
                // Calling this again after initialization has completed is a no-op.
                HRESULT Initialize() noexcept
                {
                    HRESULT hr = S_OK;

                    if (m_deviceCallbackToken == GAMEINPUT_INVALID_CALLBACK_TOKEN_VALUE)
                    {
                        AcquireSRWLockExclusive(&m_initLock);

                            if (m_deviceCallbackToken == GAMEINPUT_INVALID_CALLBACK_TOKEN_VALUE)
                            {
                                hr = GameInputCreate(&m_gameInput);
                                if (SUCCEEDED(hr))
                                {
                                    GameInputCallbackToken deviceCallbackToken;
                                    hr = m_gameInput->RegisterDeviceCallback(
                                        nullptr,
                                        GameInputKindGamepad,
                                        GameInputDeviceConnected,
                                        GameInputBlockingEnumeration,
                                        this,
                                        OnGameInputDevice,
                                        &deviceCallbackToken);

                                    if (SUCCEEDED(hr))
                                    {
                                        m_deviceCallbackToken = deviceCallbackToken;
                                    }

                                    else
                                    {
                                        m_gameInput->Release();
                                        m_gameInput = nullptr;
                                    }
                                }
                            }

                        ReleaseSRWLockExclusive(&m_initLock);
                    }

                    return hr;
                }

                // This ensures the GameInput device callback is unregistered, and
                // that all references to GameInput objects have been released.
                void Uninitialize() noexcept
                {
                    AcquireSRWLockExclusive(&m_initLock);

                        if (m_deviceCallbackToken != GAMEINPUT_INVALID_CALLBACK_TOKEN_VALUE)
                        {
                            m_gameInput->UnregisterCallback(m_deviceCallbackToken, UINT64_MAX);

                            for (DeviceMapEntry & entry : m_deviceMap)
                            {
                                entry.RemoveDevice(nullptr);
                            }

                            m_gameInput->Release();
                            m_gameInput = nullptr;
                            m_deviceCallbackToken = GAMEINPUT_INVALID_CALLBACK_TOKEN_VALUE;
                        }

                    ReleaseSRWLockExclusive(&m_initLock);
                }

            private:

                DeviceMapEntry m_deviceMap[XUSER_MAX_COUNT];
                std::atomic<GameInputCallbackToken> m_deviceCallbackToken;
                IGameInput * m_gameInput;
                SRWLOCK m_initLock;

                static void CALLBACK OnGameInputDevice(
                    _In_ GameInputCallbackToken callbackToken,
                    _In_ void * context,
                    _In_ IGameInputDevice * device,
                    _In_ uint64_t timestamp,
                    _In_ GameInputDeviceStatus currentStatus,
                    _In_ GameInputDeviceStatus previousStatus) noexcept
                {
                    UNREFERENCED_PARAMETER(callbackToken);
                    UNREFERENCED_PARAMETER(timestamp);
                    UNREFERENCED_PARAMETER(previousStatus);

                    // The GameInput API serializes all callbacks, so it's
                    // guaranteed that only one thread can be calling this
                    // function at a time.  By extension, this also applies
                    // to the DeviceMapEntry functions that are called below.

                    DeviceMap * const pThis = static_cast<DeviceMap *>(context);
                    for (DeviceMapEntry & entry : pThis->m_deviceMap)
                    {
                        if ((currentStatus & GameInputDeviceConnected)
                            ? entry.AssignDevice(device, pThis->m_gameInput)
                            : entry.RemoveDevice(device)) break;
                    }
                }
        };

        inline DeviceMap g_deviceMap;

        #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE
        inline std::atomic_bool g_isEnabled(true);
        #endif

        // This is the shared logic for XInputGetState and XInputGetStateWithToken.
        inline DWORD XInputGetStateInternal(
            _In_ DWORD deviceIndex,
            _Out_ XINPUT_STATE * state,
            _Outptr_opt_result_maybenull_ IGameInputReading ** sourceReading) noexcept
        {
            DWORD result;
            auto deviceRef = g_deviceMap.GetDeviceReference(deviceIndex, result);
            if (result == ERROR_SUCCESS)
            {
                IGameInputReading * reading;
                HRESULT hr = deviceRef.GetGameInput()->GetCurrentReading(GameInputKindGamepad, deviceRef.GetDevice(), &reading);
                if (SUCCEEDED(hr))
                {
                    #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE
                    if (g_isEnabled) {
                    #endif

                        GameInputGamepadState gamepadState;
                        reading->GetGamepadState(&gamepadState);

                        state->dwPacketNumber = static_cast<DWORD>(reading->GetSequenceNumber(GameInputKindGamepad));

                        state->Gamepad.wButtons = static_cast<WORD>(
                            ((gamepadState.buttons & 0x0003) << 4) |
                            ((gamepadState.buttons & 0x003C) << 10) |
                            ((gamepadState.buttons & 0x0C00) >> 2) |
                            ((gamepadState.buttons & 0x33C0) >> 6));

                        state->Gamepad.bLeftTrigger = static_cast<BYTE>(floorf((gamepadState.leftTrigger * BYTE_MAX) + 0.5f));
                        state->Gamepad.bRightTrigger = static_cast<BYTE>(floorf((gamepadState.rightTrigger * BYTE_MAX) + 0.5f));

                        state->Gamepad.sThumbLX = (gamepadState.leftThumbstickX >= 0)
                            ? static_cast<SHORT>(floorf((gamepadState.leftThumbstickX * SHORT_MAX) + 0.5f))
                            : static_cast<SHORT>(ceilf((gamepadState.leftThumbstickX * -SHORT_MIN) - 0.5f));

                        state->Gamepad.sThumbLY = (gamepadState.leftThumbstickY >= 0)
                            ? static_cast<SHORT>(floorf((gamepadState.leftThumbstickY * SHORT_MAX) + 0.5f))
                            : static_cast<SHORT>(ceilf((gamepadState.leftThumbstickY * -SHORT_MIN) - 0.5f));

                        state->Gamepad.sThumbRX = (gamepadState.rightThumbstickX >= 0)
                            ? static_cast<SHORT>(floorf((gamepadState.rightThumbstickX * SHORT_MAX) + 0.5f))
                            : static_cast<SHORT>(ceilf((gamepadState.rightThumbstickX * -SHORT_MIN) - 0.5f));

                        state->Gamepad.sThumbRY = (gamepadState.rightThumbstickY >= 0)
                            ? static_cast<SHORT>(floorf((gamepadState.rightThumbstickY * SHORT_MAX) + 0.5f))
                            : static_cast<SHORT>(ceilf((gamepadState.rightThumbstickY * -SHORT_MIN) - 0.5f));

                    #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE
                    } else memset(state, 0, sizeof(*state));
                    #endif

                    if (sourceReading) *sourceReading = reading;
                    else reading->Release();
                    return result;
                }

                result = ERROR_DEVICE_NOT_CONNECTED;
            }

            memset(state, 0, sizeof(*state));
            if (sourceReading) *sourceReading = nullptr;
            return result;
        }

        // This is the shared logic for XInputSetState and XInputSetStateEx.
        inline DWORD XInputSetStateInternal(
            _In_ DWORD deviceIndex,
            _In_ XINPUT_VIBRATION_EX const * vibration
            #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE
          , _In_ bool useLastVibration = false
            #endif
            ) noexcept
        {
            DWORD result;
            auto deviceRef = g_deviceMap.GetDeviceReference(deviceIndex, result);
            if (result == ERROR_SUCCESS)
            {
                #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE
                if (!useLastVibration) deviceRef.SetLastVibration(*vibration);
                XINPUT_VIBRATION_EX newVibration;
                vibration = &newVibration;
                while (g_isEnabled)
                {
                    newVibration = deviceRef.GetLastVibration();
                #endif

                    GameInputRumbleParams const rumbleParams =
                    {
                        static_cast<float>(vibration->wLeftMotorSpeed) / WORD_MAX,
                        static_cast<float>(vibration->wRightMotorSpeed) / WORD_MAX,
                        static_cast<float>(vibration->wLeftTriggerSpeed) / WORD_MAX,
                        static_cast<float>(vibration->wRightTriggerSpeed) / WORD_MAX
                    };

                    deviceRef.GetDevice()->SetRumbleState(&rumbleParams);

                #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE
                    if (g_isEnabled)
                    {
                        XINPUT_VIBRATION_EX const lastVibration = deviceRef.GetLastVibration();
                        if (memcmp(&lastVibration, &newVibration, sizeof(XINPUT_VIBRATION_EX)) == 0) break;
                        continue;
                    }

                    deviceRef.GetDevice()->SetRumbleState(nullptr);
                }
                #endif
            }

            return result;
        }

        #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTGETKEYSTROKE

        constexpr uint32_t GamepadVkeyToIndex(_In_ WORD vkey) noexcept
        {
            return static_cast<uint32_t>(((vkey & 0x30) >> 1) + (vkey & 0x7));
        }

        constexpr WORD GamepadIndexToVkey(_In_ uint32_t index) noexcept
        {
            return static_cast<WORD>(0x5800 + ((index & 0x18) << 1) + (index & 0x7));
        }

        // This is the core logic for XInputGetKeystroke.  This function is a bit more
        // complicated than it needs to be, because it attempts to mirror the behavior
        // of the real XInputGetKeystroke function (which is somewhat unusual).
        inline DWORD XInputGetKeystrokeInternal(
            _In_ DWORD deviceIndex,
            _Out_ XINPUT_KEYSTROKE * keystroke) noexcept
        {
            static constexpr float c_triggerThreshold = 0.1f;
            static constexpr float c_thumbstickThreshold = 0.7f;
            static constexpr DWORD c_repeatDelayMs = 400;
            static constexpr DWORD c_repeatIntervalMs = 100;

            static ULONGLONG s_lastKeyTime = 0;
            static uint32_t s_lastKeyIndex = 0;
            static bool s_lastKeyRepeated = false;
            static bool s_lastKeyValid = false;

            DWORD result;
            auto deviceRef = g_deviceMap.GetDeviceReference(deviceIndex, result);
            if (result == ERROR_SUCCESS)
            {
                IGameInputReading * reading;
                HRESULT hr = deviceRef.GetGameInput()->GetCurrentReading(GameInputKindGamepad, deviceRef.GetDevice(), &reading);
                if (SUCCEEDED(hr))
                {
                    uint32_t keyState;

                    #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE
                    if (g_isEnabled) {
                    #endif

                        // This code gets the current gamepad state, and converts it into a
                        // bitmap where each bit corresponds to one of the gamepad vkey values.
                        GameInputGamepadState gamepadState;
                        reading->GetGamepadState(&gamepadState);

                        keyState = static_cast<uint32_t>(
                            ((gamepadState.buttons & 0x33C0) << 2) |
                            ((gamepadState.buttons & 0x0003) << 12) |
                            ((gamepadState.buttons & 0x003C) >> 2) |
                            ((gamepadState.buttons & 0x0C00) >> 6));

                        if (gamepadState.leftTrigger >= c_triggerThreshold)
                            keyState |= GamepadVkeyToIndex(VK_PAD_LTRIGGER);

                        if (gamepadState.rightTrigger >= c_triggerThreshold)
                            keyState |= GamepadVkeyToIndex(VK_PAD_RTRIGGER);

                        if (gamepadState.leftThumbstickX >= c_thumbstickThreshold)
                        {
                            keyState |= (gamepadState.leftThumbstickY >= c_thumbstickThreshold)  ? GamepadVkeyToIndex(VK_PAD_LTHUMB_UPRIGHT) :
                                        (gamepadState.leftThumbstickY <= -c_thumbstickThreshold) ? GamepadVkeyToIndex(VK_PAD_LTHUMB_DOWNRIGHT) :
                                                                                                   GamepadVkeyToIndex(VK_PAD_LTHUMB_RIGHT);
                        }
                        else if (gamepadState.leftThumbstickX <= -c_thumbstickThreshold)
                        {
                            keyState |= (gamepadState.leftThumbstickY >= c_thumbstickThreshold)  ? GamepadVkeyToIndex(VK_PAD_LTHUMB_UPLEFT) :
                                        (gamepadState.leftThumbstickY <= -c_thumbstickThreshold) ? GamepadVkeyToIndex(VK_PAD_LTHUMB_DOWNLEFT) :
                                                                                                   GamepadVkeyToIndex(VK_PAD_LTHUMB_LEFT);
                        }
                        else
                        {
                            keyState |= (gamepadState.leftThumbstickY >= c_thumbstickThreshold)  ? GamepadVkeyToIndex(VK_PAD_LTHUMB_UP) :
                                        (gamepadState.leftThumbstickY <= -c_thumbstickThreshold) ? GamepadVkeyToIndex(VK_PAD_LTHUMB_DOWN) :
                                                                                                   0;
                        }

                        if (gamepadState.rightThumbstickX >= c_thumbstickThreshold)
                        {
                            keyState |= (gamepadState.rightThumbstickY >= c_thumbstickThreshold)  ? GamepadVkeyToIndex(VK_PAD_RTHUMB_UPRIGHT) :
                                        (gamepadState.rightThumbstickY <= -c_thumbstickThreshold) ? GamepadVkeyToIndex(VK_PAD_RTHUMB_DOWNRIGHT) :
                                                                                                    GamepadVkeyToIndex(VK_PAD_RTHUMB_RIGHT);
                        }
                        else if (gamepadState.rightThumbstickX <= -c_thumbstickThreshold)
                        {
                            keyState |= (gamepadState.rightThumbstickY >= c_thumbstickThreshold)  ? GamepadVkeyToIndex(VK_PAD_RTHUMB_UPLEFT) :
                                        (gamepadState.rightThumbstickY <= -c_thumbstickThreshold) ? GamepadVkeyToIndex(VK_PAD_RTHUMB_DOWNLEFT) :
                                                                                                    GamepadVkeyToIndex(VK_PAD_RTHUMB_LEFT);
                        }
                        else
                        {
                            keyState |= (gamepadState.rightThumbstickY >= c_thumbstickThreshold)  ? GamepadVkeyToIndex(VK_PAD_RTHUMB_UP) :
                                        (gamepadState.rightThumbstickY <= -c_thumbstickThreshold) ? GamepadVkeyToIndex(VK_PAD_RTHUMB_DOWN) :
                                                                                                    0;
                        }

                    #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE
                    } else keyState = 0;
                    #endif

                    reading->Release();

                    uint32_t lastKeyState = deviceRef.GetLastKeyState();
                    uint32_t keyStateDelta = keyState ^ lastKeyState;

                    // Check each bit in the key state bitmap to see if it has changed.
                    // If so, generate the appropriate key pressed/released state.
                    for (uint32_t keyIndex = 0; keyIndex < 32; keyIndex++)
                    {
                        uint32_t bitMask = 1UL << keyIndex;
                        if (keyStateDelta & bitMask)
                        {
                            keystroke->Unicode = 0;
                            keystroke->UserIndex = static_cast<BYTE>(deviceIndex);
                            keystroke->HidCode = 0;

                            // A key was released.  Key releases are always reported by
                            // XInputGetKeystroke with higher priority than key presses.
                            if (!(keyState & bitMask))
                            {
                                keystroke->VirtualKey = GamepadIndexToVkey(keyIndex);
                                keystroke->Flags = XINPUT_KEYSTROKE_KEYUP;
                                deviceRef.SetLastKeyState(lastKeyState & ~bitMask);
                                if (s_lastKeyValid && (keyIndex == s_lastKeyIndex)) s_lastKeyValid = false;
                            }

                            // A key was pressed, but a previous key is still being
                            // reported as pressed (so it needs to be released first).
                            else if (s_lastKeyValid)
                            {
                                keystroke->VirtualKey = GamepadIndexToVkey(s_lastKeyIndex);
                                keystroke->Flags = XINPUT_KEYSTROKE_KEYUP;
                                deviceRef.SetLastKeyState(lastKeyState & ~(1UL << s_lastKeyIndex));
                                s_lastKeyValid = false;
                            }

                            // A key was pressed and no other key is being reported as pressed.
                            else
                            {
                                keystroke->VirtualKey = GamepadIndexToVkey(keyIndex);
                                keystroke->Flags = XINPUT_KEYSTROKE_KEYDOWN;
                                deviceRef.SetLastKeyState(lastKeyState | bitMask);
                                s_lastKeyTime = GetTickCount64();
                                s_lastKeyIndex = keyIndex;
                                s_lastKeyRepeated = false;
                                s_lastKeyValid = true;
                            }

                            return ERROR_SUCCESS;
                        }
                    }

                    // If the gamepad state has not changed, check to see if a key repeat should be sent.
                    if (s_lastKeyValid)
                    {
                        ULONGLONG currentTime = GetTickCount64();
                        if ((currentTime - s_lastKeyTime) >= (s_lastKeyRepeated ? c_repeatIntervalMs : c_repeatDelayMs))
                        {
                            keystroke->VirtualKey = GamepadIndexToVkey(s_lastKeyIndex);
                            keystroke->Unicode = 0;
                            keystroke->Flags = XINPUT_KEYSTROKE_KEYDOWN | XINPUT_KEYSTROKE_REPEAT;
                            keystroke->UserIndex = static_cast<BYTE>(deviceIndex);
                            keystroke->HidCode = 0;
                            s_lastKeyTime = currentTime;
                            s_lastKeyRepeated = true;
                            return ERROR_SUCCESS;
                        }
                    }

                    result = ERROR_EMPTY;
                }

                result = ERROR_DEVICE_NOT_CONNECTED;
            }

            memset(keystroke, 0, sizeof(*keystroke));
            return result;
        }

        #endif   // #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTGETKEYSTROKE

    }   // namespace Details

    #ifdef XINPUT_ON_GAMEINPUT_EXPLICIT_INITIALIZATION

    HRESULT XInputOnGameInputInitialize() noexcept
    {
        return Details::g_deviceMap.Initialize();
    }

    void XInputOnGameInputUninitialize() noexcept
    {
        Details::g_deviceMap.Uninitialize();
    }

    #endif   // #ifdef XINPUT_ON_GAMEINPUT_EXPLICIT_INITIALIZATION

    DWORD XInputGetState(
        _In_ DWORD dwUserIndex,
        _Out_ XINPUT_STATE * pState) noexcept
    {
        return Details::XInputGetStateInternal(dwUserIndex, pState, nullptr);
    }

    DWORD XInputGetStateWithToken(
        _In_ DWORD dwUserIndex,
        _In_ UINT64 framePipelineToken,
        _Out_ XINPUT_STATE * pState) noexcept
    {
        IGameInputReading * sourceReading;
        DWORD result = Details::XInputGetStateInternal(dwUserIndex, pState, &sourceReading);
        if (result == ERROR_SUCCESS)
        {
            //sourceReading->TagWithFrameToken(framePipelineToken);
            UNREFERENCED_PARAMETER(framePipelineToken);
            sourceReading->Release();
        }

        return result;
    }

    DWORD XInputSetState(
        _In_ DWORD dwUserIndex,
        _In_ XINPUT_VIBRATION const * pVibration) noexcept
    {
        XINPUT_VIBRATION_EX vibration{ pVibration->wLeftMotorSpeed, pVibration->wRightMotorSpeed, 0, 0 };
        return Details::XInputSetStateInternal(dwUserIndex, &vibration);
    }

    DWORD XInputSetStateEx(
        _In_ DWORD dwUserIndex,
        _In_ XINPUT_VIBRATION_EX const * pVibration) noexcept
    {
        return Details::XInputSetStateInternal(dwUserIndex, pVibration);
    }

    DWORD XInputGetCapabilities(
        _In_ DWORD dwUserIndex,
        _In_ DWORD dwFlags,
        _Out_ XINPUT_CAPABILITIES * pCapabilities) noexcept
    {
        DWORD result;
        auto deviceRef = Details::g_deviceMap.GetDeviceReference(dwUserIndex, result);
        if (result == ERROR_SUCCESS)
        {
            if ((dwFlags & ~XINPUT_FLAG_GAMEPAD) == 0)
            {
                GameInputDeviceInfo const * deviceInfo = deviceRef.GetDevice()->GetDeviceInfo();
                GameInputDeviceCapabilities const capabilities = deviceInfo->capabilities;
                GameInputKind const supportedInput = deviceInfo->supportedInput;
                GameInputRumbleMotors const supportedRumbleMotors = deviceInfo->supportedRumbleMotors;

                pCapabilities->Type = XINPUT_DEVTYPE_GAMEPAD;
                pCapabilities->SubType = XINPUT_DEVSUBTYPE_GAMEPAD;

                pCapabilities->Flags =
                    ((capabilities & GameInputDeviceCapabilityAudio) ? XINPUT_CAPS_VOICE_SUPPORTED : 0U) |
                    ((capabilities & GameInputDeviceCapabilityPluginModule) ? XINPUT_CAPS_PMD_SUPPORTED : 0U) |
                    ((capabilities & GameInputDeviceCapabilitySynchronization) ? XINPUT_CAPS_INPUT_SYNC : 0U) |
                    ((capabilities & GameInputDeviceCapabilityWireless) ? XINPUT_CAPS_WIRELESS : 0U) |
                    (!(supportedInput & GameInputKindUiNavigation) ? XINPUT_CAPS_NO_NAVIGATION : 0U) |
                    ((supportedRumbleMotors & (GameInputRumbleLowFrequency | GameInputRumbleHighFrequency)) ? XINPUT_CAPS_FFB_SUPPORTED : 0U) |
                    ((supportedRumbleMotors & (GameInputRumbleLeftTrigger | GameInputRumbleRightTrigger)) ? XINPUT_CAPS_TRIGGER_FEEDBACK : 0U);

                memset(&pCapabilities->Gamepad, 0xFF, sizeof(pCapabilities->Gamepad));
                pCapabilities->Gamepad.wButtons =
                    XINPUT_GAMEPAD_MENU | XINPUT_GAMEPAD_VIEW | XINPUT_GAMEPAD_A | XINPUT_GAMEPAD_B | XINPUT_GAMEPAD_X | XINPUT_GAMEPAD_Y |
                    XINPUT_GAMEPAD_LEFT_SHOULDER | XINPUT_GAMEPAD_RIGHT_SHOULDER | XINPUT_GAMEPAD_LEFT_THUMB | XINPUT_GAMEPAD_RIGHT_THUMB |
                    XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_DOWN | XINPUT_GAMEPAD_DPAD_LEFT | XINPUT_GAMEPAD_DPAD_RIGHT;

                pCapabilities->Vibration.wLeftMotorSpeed = (supportedRumbleMotors & GameInputRumbleLowFrequency) ? WORD_MAX : 0U;
                pCapabilities->Vibration.wRightMotorSpeed = (supportedRumbleMotors & GameInputRumbleHighFrequency) ? WORD_MAX : 0U;

                return result;
            }

            result = ERROR_BAD_ARGUMENTS;
        }

        memset(pCapabilities, 0, sizeof(*pCapabilities));
        return result;
    }

    #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE

    void XInputEnable(
        _In_ BOOL enable) noexcept
    {
        static SRWLOCK EnableLock = SRWLOCK_INIT;
        AcquireSRWLockExclusive(&EnableLock);

            if (Details::g_isEnabled.exchange(!!enable) != !!enable)
            {
                for (DWORD index = 0; index < XUSER_MAX_COUNT; index++)
                {
                    if (enable)
                    {
                        XINPUT_VIBRATION_EX vibration{ };
                        Details::XInputSetStateInternal(index, &vibration, true);
                    }
                    else
                    {
                        DWORD result;
                        auto deviceRef = Details::g_deviceMap.GetDeviceReference(index, result);
                        if (result == ERROR_SUCCESS) deviceRef.GetDevice()->SetRumbleState(nullptr);
                    }
                }
            }

        ReleaseSRWLockExclusive(&EnableLock);
    }

    #endif   // #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTENABLE

    DWORD XInputGetBatteryInformation(
        _In_ DWORD dwUserIndex,
        _In_ BYTE devType,
        _Out_ XINPUT_BATTERY_INFORMATION * pBatteryInformation) noexcept
    {
        DWORD result;
        auto deviceRef = Details::g_deviceMap.GetDeviceReference(dwUserIndex, result);
        if (result == ERROR_SUCCESS)
        {
            if (devType == BATTERY_DEVTYPE_GAMEPAD)
            {
                GameInputBatteryState batteryState;
                deviceRef.GetDevice()->GetBatteryState(&batteryState);

                pBatteryInformation->BatteryType =
                    (batteryState.status == GameInputBatteryUnknown)     ? BATTERY_TYPE_UNKNOWN :
                    (batteryState.status == GameInputBatteryNotPresent)  ? BATTERY_TYPE_DISCONNECTED :
                    (batteryState.status == GameInputBatteryDischarging) ? (isnan(batteryState.maxChargeRate) ? BATTERY_TYPE_ALKALINE : BATTERY_TYPE_NIMH) :
                                                                           BATTERY_TYPE_WIRED;

                float const batteryLevel = batteryState.remainingCapacity / batteryState.fullChargeCapacity;
                pBatteryInformation->BatteryLevel = (batteryLevel > 0.7f) ? BATTERY_LEVEL_FULL :
                                                    (batteryLevel > 0.4f) ? BATTERY_LEVEL_MEDIUM :
                                                    (batteryLevel > 0.1f) ? BATTERY_LEVEL_LOW :
                                                                            BATTERY_LEVEL_EMPTY;
                return result;
            }

            else if (devType == BATTERY_DEVTYPE_HEADSET)
            {
                GameInputDeviceStatus const deviceStatus = deviceRef.GetDevice()->GetDeviceStatus();
                result = (deviceStatus & (GameInputDeviceAudioCapture | GameInputDeviceAudioRender))
                    ? static_cast<DWORD>(ERROR_SUCCESS)
                    : static_cast<DWORD>(ERROR_DEVICE_NOT_CONNECTED);
            }

            else
            {
                result = ERROR_BAD_ARGUMENTS;
            }
        }

        pBatteryInformation->BatteryType = BATTERY_TYPE_UNKNOWN;
        pBatteryInformation->BatteryLevel = BATTERY_LEVEL_FULL;
        return result;
    }

    #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTGETKEYSTROKE

    DWORD XInputGetKeystroke(
        _In_ DWORD dwUserIndex,
        _Reserved_ DWORD dwReserved,
        _Out_ XINPUT_KEYSTROKE * pKeystroke) noexcept
    {
        UNREFERENCED_PARAMETER(dwReserved);

        DWORD result = ERROR_EMPTY;

        static SRWLOCK KeystrokeLock = SRWLOCK_INIT;
        AcquireSRWLockExclusive(&KeystrokeLock);

            if (dwUserIndex != XUSER_INDEX_ANY)
            {
                result = Details::XInputGetKeystrokeInternal(dwUserIndex, pKeystroke);
            }

            else for (DWORD index = 0; index < XUSER_MAX_COUNT; index++)
            {
                DWORD localResult = Details::XInputGetKeystrokeInternal(index, pKeystroke);
                if (localResult == ERROR_SUCCESS)
                {
                    pKeystroke->UserIndex = XUSER_INDEX_ANY;
                    result = localResult;
                    break;
                }
            }

        ReleaseSRWLockExclusive(&KeystrokeLock);
        return result;
    }

    #endif   // #ifndef XINPUT_ON_GAMEINPUT_NO_XINPUTGETKEYSTROKE

    DWORD XInputGetAudioDeviceIds(
        _In_ DWORD dwUserIndex,
        _Out_writes_opt_z_(*pRenderCount) LPWSTR pRenderDeviceId,
        _Inout_opt_ UINT * pRenderCount,
        _Out_writes_opt_z_(*pCaptureCount) LPWSTR pCaptureDeviceId,
        _Inout_opt_ UINT * pCaptureCount) noexcept
    {
        DWORD result;
        auto deviceRef = Details::g_deviceMap.GetDeviceReference(dwUserIndex, result);
        if (result == ERROR_SUCCESS)
        {
            if (pRenderCount || pCaptureCount)
            {
                if (pRenderCount)
                {
                    *pRenderDeviceId = L'\0';
                    *pRenderCount = 0;
                }

                if (pCaptureCount)
                {
                    *pCaptureDeviceId = L'\0';
                    *pCaptureCount = 0;
                }

                return result;
            }

            result = ERROR_BAD_ARGUMENTS;
        }

        if (pRenderCount)
        {
            if (pRenderDeviceId && *pRenderCount) *pRenderDeviceId = L'\0';
            *pRenderCount = 0;
        }

        if (pCaptureCount)
        {
            if (pCaptureDeviceId && *pCaptureCount) *pCaptureDeviceId = L'\0';
            *pCaptureCount = 0;
        }

        return result;
    }

    DWORD XInputGetDeviceId(
        _In_ DWORD dwUserIndex,
        _Out_ APP_LOCAL_DEVICE_ID * pDeviceId) noexcept
    {
        DWORD result;
        auto deviceRef = Details::g_deviceMap.GetDeviceReference(dwUserIndex, result);
        if (result == ERROR_SUCCESS)
        {
            GameInputDeviceInfo const * deviceInfo = deviceRef.GetDevice()->GetDeviceInfo();
            *pDeviceId = deviceInfo->deviceId;
            return result;
        }

        memset(pDeviceId, 0, sizeof(*pDeviceId));
        return result;
    }

}   // namespace XInputOnGameInput

#endif   // #ifdef __cplusplus
#endif   // #ifdef __xinputongameinput_h__
