

/* this ALWAYS GENERATED file contains the definitions for the interfaces */


 /* File created by MIDL compiler version 8.01.0628 */
/* @@MIDL_FILE_HEADING(  ) */



/* verify that the <rpcndr.h> version is high enough to compile this file*/
#ifndef __REQUIRED_RPCNDR_H_VERSION__
#define __REQUIRED_RPCNDR_H_VERSION__ 500
#endif

/* verify that the <rpcsal.h> version is high enough to compile this file*/
#ifndef __REQUIRED_RPCSAL_H_VERSION__
#define __REQUIRED_RPCSAL_H_VERSION__ 100
#endif

#include "rpc.h"
#include "rpcndr.h"

#ifndef __RPCNDR_H_VERSION__
#error this stub requires an updated version of <rpcndr.h>
#endif /* __RPCNDR_H_VERSION__ */

#ifndef COM_NO_WINDOWS_H
#include "windows.h"
#include "ole2.h"
#endif /*COM_NO_WINDOWS_H*/

#ifndef __xtfconsolecontrol_h__
#define __xtfconsolecontrol_h__

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

/* Forward Declarations */ 

#ifndef __IXtfRunningProcessCallback_FWD_DEFINED__
#define __IXtfRunningProcessCallback_FWD_DEFINED__
typedef interface IXtfRunningProcessCallback IXtfRunningProcessCallback;

#endif 	/* __IXtfRunningProcessCallback_FWD_DEFINED__ */


#ifndef __IXtfConfigSettingsCallback_FWD_DEFINED__
#define __IXtfConfigSettingsCallback_FWD_DEFINED__
typedef interface IXtfConfigSettingsCallback IXtfConfigSettingsCallback;

#endif 	/* __IXtfConfigSettingsCallback_FWD_DEFINED__ */


#ifndef __IXtfConsoleControlClient_FWD_DEFINED__
#define __IXtfConsoleControlClient_FWD_DEFINED__
typedef interface IXtfConsoleControlClient IXtfConsoleControlClient;

#endif 	/* __IXtfConsoleControlClient_FWD_DEFINED__ */


#ifndef __XtfConsoleControlClient_FWD_DEFINED__
#define __XtfConsoleControlClient_FWD_DEFINED__

#ifdef __cplusplus
typedef class XtfConsoleControlClient XtfConsoleControlClient;
#else
typedef struct XtfConsoleControlClient XtfConsoleControlClient;
#endif /* __cplusplus */

#endif 	/* __XtfConsoleControlClient_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"

#ifdef __cplusplus
extern "C"{
#endif 


/* interface __MIDL_itf_xtfconsolecontrol_0000_0000 */
/* [local] */ 

#define	XTFSHUTDOWN_REBOOT	( 0x1 )

#define	XTFSHUTDOWN_POWER_MODE_AWARE	( 0x2 )

#define	XTFSHUTDOWN_MASK	( XTFSHUTDOWN_REBOOT )

typedef struct XTFPROCESSINFO
    {
    DWORD dwProcessId;
    LPCWSTR pszImageFileName;
    } 	XTFPROCESSINFO;

typedef struct XTFPROCESSINFO *LPXTFPROCESSINFO;

typedef const XTFPROCESSINFO *LPCXTFPROCESSINFO;

typedef struct XTFSYSTEMTIME
    {
    WORD wYear;
    WORD wMonth;
    WORD wDayOfWeek;
    WORD wDay;
    WORD wHour;
    WORD wMinute;
    WORD wSecond;
    WORD wMilliseconds;
    } 	XTFSYSTEMTIME;

typedef struct XTFSYSTEMTIME *PXTFSYSTEMTIME;

typedef struct XTFCONFIGSETTING
    {
    LPCWSTR pszSettingName;
    LPCWSTR pszSettingValue;
    } 	XTFCONFIGSETTING;

typedef struct XTFCONFIGSETTING *PXTFCONFIGSETTING;



extern RPC_IF_HANDLE __MIDL_itf_xtfconsolecontrol_0000_0000_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfconsolecontrol_0000_0000_v0_0_s_ifspec;

#ifndef __IXtfRunningProcessCallback_INTERFACE_DEFINED__
#define __IXtfRunningProcessCallback_INTERFACE_DEFINED__

/* interface IXtfRunningProcessCallback */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfRunningProcessCallback;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("16FDAA14-5B55-4592-9EB7-325D6F8F64AE")
    IXtfRunningProcessCallback : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE OnFoundProcess( 
            /* [in] */ LPCXTFPROCESSINFO pProcessData) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfRunningProcessCallbackVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfRunningProcessCallback * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfRunningProcessCallback * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfRunningProcessCallback * This);
        
        HRESULT ( STDMETHODCALLTYPE *OnFoundProcess )( 
            IXtfRunningProcessCallback * This,
            /* [in] */ LPCXTFPROCESSINFO pProcessData);
        
        END_INTERFACE
    } IXtfRunningProcessCallbackVtbl;

    interface IXtfRunningProcessCallback
    {
        CONST_VTBL struct IXtfRunningProcessCallbackVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfRunningProcessCallback_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfRunningProcessCallback_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfRunningProcessCallback_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfRunningProcessCallback_OnFoundProcess(This,pProcessData)	\
    ( (This)->lpVtbl -> OnFoundProcess(This,pProcessData) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfRunningProcessCallback_INTERFACE_DEFINED__ */


#ifndef __IXtfConfigSettingsCallback_INTERFACE_DEFINED__
#define __IXtfConfigSettingsCallback_INTERFACE_DEFINED__

/* interface IXtfConfigSettingsCallback */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfConfigSettingsCallback;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("056C11D8-B04F-4F0B-8573-EB957472C096")
    IXtfConfigSettingsCallback : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE OnFoundSetting( 
            /* [in] */ const PXTFCONFIGSETTING pSetting) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfConfigSettingsCallbackVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfConfigSettingsCallback * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfConfigSettingsCallback * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfConfigSettingsCallback * This);
        
        HRESULT ( STDMETHODCALLTYPE *OnFoundSetting )( 
            IXtfConfigSettingsCallback * This,
            /* [in] */ const PXTFCONFIGSETTING pSetting);
        
        END_INTERFACE
    } IXtfConfigSettingsCallbackVtbl;

    interface IXtfConfigSettingsCallback
    {
        CONST_VTBL struct IXtfConfigSettingsCallbackVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfConfigSettingsCallback_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfConfigSettingsCallback_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfConfigSettingsCallback_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfConfigSettingsCallback_OnFoundSetting(This,pSetting)	\
    ( (This)->lpVtbl -> OnFoundSetting(This,pSetting) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfConfigSettingsCallback_INTERFACE_DEFINED__ */


#ifndef __IXtfConsoleControlClient_INTERFACE_DEFINED__
#define __IXtfConsoleControlClient_INTERFACE_DEFINED__

/* interface IXtfConsoleControlClient */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfConsoleControlClient;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("B0332DEF-2C16-43BE-80C4-9124906F3521")
    IXtfConsoleControlClient : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE ShutdownConsole( 
            /* [in] */ DWORD dwFlags) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE UpdatesPending( 
            /* [retval][out] */ BOOL *pfUpdatesPending) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetRunningProcesses( 
            /* [in] */ IXtfRunningProcessCallback *pCallback) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetSystemTime( 
            /* [out] */ XTFSYSTEMTIME *pSystemTime) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetConfigValue( 
            /* [in] */ LPCWSTR pszKey,
            /* [retval][out] */ LPBSTR pszValue) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SetConfigValue( 
            /* [in] */ LPCWSTR pszKey,
            /* [in] */ LPCWSTR pszValue) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetAllSettings( 
            /* [size_is][size_is][out] */ XTFCONFIGSETTING **pConfigSettings,
            /* [retval][out] */ int *count) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetConfigSettings( 
            /* [in] */ IXtfConfigSettingsCallback *pCallback) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GenerateStackDump( 
            /* [in] */ UINT32 ProcessId,
            /* [in] */ UINT32 DumpType,
            /* [in] */ LPCWSTR ImageName,
            /* [retval][out] */ LPBSTR FilePath) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE QueryConnectedStandby( 
            /* [out] */ BOOL *pfIsInConnectedStandby,
            /* [out] */ BOOL *pfAllowsInstantOn) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE QueryConnectedStandbyEx( 
            /* [out] */ BOOL *pfIsInConnectedStandby,
            /* [out] */ BOOL *pfAllowsInstantOn,
            /* [out] */ BOOL *pfAllowsXboxAppConnections) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE QueryConnectedStandbyEx2( 
            /* [in] */ UINT32 retryMax,
            /* [in] */ UINT32 timeout,
            /* [out] */ BOOL *pfIsInConnectedStandby,
            /* [out] */ BOOL *pfAllowsInstantOn,
            /* [out] */ BOOL *pfAllowsXboxAppConnections) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SendMessageToUpdateSvc( 
            /* [in] */ UINT32 Message) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfConsoleControlClientVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfConsoleControlClient * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfConsoleControlClient * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfConsoleControlClient * This);
        
        HRESULT ( STDMETHODCALLTYPE *ShutdownConsole )( 
            IXtfConsoleControlClient * This,
            /* [in] */ DWORD dwFlags);
        
        HRESULT ( STDMETHODCALLTYPE *UpdatesPending )( 
            IXtfConsoleControlClient * This,
            /* [retval][out] */ BOOL *pfUpdatesPending);
        
        HRESULT ( STDMETHODCALLTYPE *GetRunningProcesses )( 
            IXtfConsoleControlClient * This,
            /* [in] */ IXtfRunningProcessCallback *pCallback);
        
        HRESULT ( STDMETHODCALLTYPE *GetSystemTime )( 
            IXtfConsoleControlClient * This,
            /* [out] */ XTFSYSTEMTIME *pSystemTime);
        
        HRESULT ( STDMETHODCALLTYPE *GetConfigValue )( 
            IXtfConsoleControlClient * This,
            /* [in] */ LPCWSTR pszKey,
            /* [retval][out] */ LPBSTR pszValue);
        
        HRESULT ( STDMETHODCALLTYPE *SetConfigValue )( 
            IXtfConsoleControlClient * This,
            /* [in] */ LPCWSTR pszKey,
            /* [in] */ LPCWSTR pszValue);
        
        HRESULT ( STDMETHODCALLTYPE *GetAllSettings )( 
            IXtfConsoleControlClient * This,
            /* [size_is][size_is][out] */ XTFCONFIGSETTING **pConfigSettings,
            /* [retval][out] */ int *count);
        
        HRESULT ( STDMETHODCALLTYPE *GetConfigSettings )( 
            IXtfConsoleControlClient * This,
            /* [in] */ IXtfConfigSettingsCallback *pCallback);
        
        HRESULT ( STDMETHODCALLTYPE *GenerateStackDump )( 
            IXtfConsoleControlClient * This,
            /* [in] */ UINT32 ProcessId,
            /* [in] */ UINT32 DumpType,
            /* [in] */ LPCWSTR ImageName,
            /* [retval][out] */ LPBSTR FilePath);
        
        HRESULT ( STDMETHODCALLTYPE *QueryConnectedStandby )( 
            IXtfConsoleControlClient * This,
            /* [out] */ BOOL *pfIsInConnectedStandby,
            /* [out] */ BOOL *pfAllowsInstantOn);
        
        HRESULT ( STDMETHODCALLTYPE *QueryConnectedStandbyEx )( 
            IXtfConsoleControlClient * This,
            /* [out] */ BOOL *pfIsInConnectedStandby,
            /* [out] */ BOOL *pfAllowsInstantOn,
            /* [out] */ BOOL *pfAllowsXboxAppConnections);
        
        HRESULT ( STDMETHODCALLTYPE *QueryConnectedStandbyEx2 )( 
            IXtfConsoleControlClient * This,
            /* [in] */ UINT32 retryMax,
            /* [in] */ UINT32 timeout,
            /* [out] */ BOOL *pfIsInConnectedStandby,
            /* [out] */ BOOL *pfAllowsInstantOn,
            /* [out] */ BOOL *pfAllowsXboxAppConnections);
        
        HRESULT ( STDMETHODCALLTYPE *SendMessageToUpdateSvc )( 
            IXtfConsoleControlClient * This,
            /* [in] */ UINT32 Message);
        
        END_INTERFACE
    } IXtfConsoleControlClientVtbl;

    interface IXtfConsoleControlClient
    {
        CONST_VTBL struct IXtfConsoleControlClientVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfConsoleControlClient_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfConsoleControlClient_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfConsoleControlClient_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfConsoleControlClient_ShutdownConsole(This,dwFlags)	\
    ( (This)->lpVtbl -> ShutdownConsole(This,dwFlags) ) 

#define IXtfConsoleControlClient_UpdatesPending(This,pfUpdatesPending)	\
    ( (This)->lpVtbl -> UpdatesPending(This,pfUpdatesPending) ) 

#define IXtfConsoleControlClient_GetRunningProcesses(This,pCallback)	\
    ( (This)->lpVtbl -> GetRunningProcesses(This,pCallback) ) 

#define IXtfConsoleControlClient_GetSystemTime(This,pSystemTime)	\
    ( (This)->lpVtbl -> GetSystemTime(This,pSystemTime) ) 

#define IXtfConsoleControlClient_GetConfigValue(This,pszKey,pszValue)	\
    ( (This)->lpVtbl -> GetConfigValue(This,pszKey,pszValue) ) 

#define IXtfConsoleControlClient_SetConfigValue(This,pszKey,pszValue)	\
    ( (This)->lpVtbl -> SetConfigValue(This,pszKey,pszValue) ) 

#define IXtfConsoleControlClient_GetAllSettings(This,pConfigSettings,count)	\
    ( (This)->lpVtbl -> GetAllSettings(This,pConfigSettings,count) ) 

#define IXtfConsoleControlClient_GetConfigSettings(This,pCallback)	\
    ( (This)->lpVtbl -> GetConfigSettings(This,pCallback) ) 

#define IXtfConsoleControlClient_GenerateStackDump(This,ProcessId,DumpType,ImageName,FilePath)	\
    ( (This)->lpVtbl -> GenerateStackDump(This,ProcessId,DumpType,ImageName,FilePath) ) 

#define IXtfConsoleControlClient_QueryConnectedStandby(This,pfIsInConnectedStandby,pfAllowsInstantOn)	\
    ( (This)->lpVtbl -> QueryConnectedStandby(This,pfIsInConnectedStandby,pfAllowsInstantOn) ) 

#define IXtfConsoleControlClient_QueryConnectedStandbyEx(This,pfIsInConnectedStandby,pfAllowsInstantOn,pfAllowsXboxAppConnections)	\
    ( (This)->lpVtbl -> QueryConnectedStandbyEx(This,pfIsInConnectedStandby,pfAllowsInstantOn,pfAllowsXboxAppConnections) ) 

#define IXtfConsoleControlClient_QueryConnectedStandbyEx2(This,retryMax,timeout,pfIsInConnectedStandby,pfAllowsInstantOn,pfAllowsXboxAppConnections)	\
    ( (This)->lpVtbl -> QueryConnectedStandbyEx2(This,retryMax,timeout,pfIsInConnectedStandby,pfAllowsInstantOn,pfAllowsXboxAppConnections) ) 

#define IXtfConsoleControlClient_SendMessageToUpdateSvc(This,Message)	\
    ( (This)->lpVtbl -> SendMessageToUpdateSvc(This,Message) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfConsoleControlClient_INTERFACE_DEFINED__ */


/* interface __MIDL_itf_xtfconsolecontrol_0000_0003 */
/* [local] */ 

HRESULT XtfCaptureScreenshot( 
    /* [in] */ LPCWSTR address,
    /* [retval][out] */ HBITMAP *phBitmap);

HRESULT XtfCaptureLiveVideo( 
    /* [in] */ LPCWSTR address,
    /* [in] */ LPCWSTR fullFileName,
    /* [in] */ UINT32 numSeconds,
    /* [in] */ HANDLE hEvent,
    /* [in] */ HANDLE hOtherEvent);



extern RPC_IF_HANDLE __MIDL_itf_xtfconsolecontrol_0000_0003_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfconsolecontrol_0000_0003_v0_0_s_ifspec;


#ifndef __XtfConsoleControl_LIBRARY_DEFINED__
#define __XtfConsoleControl_LIBRARY_DEFINED__

/* library XtfConsoleControl */
/* [version][uuid] */ 


EXTERN_C const IID LIBID_XtfConsoleControl;

EXTERN_C const CLSID CLSID_XtfConsoleControlClient;

#ifdef __cplusplus

class DECLSPEC_UUID("56ff2064-e410-4682-9b28-368ff451b376")
XtfConsoleControlClient;
#endif
#endif /* __XtfConsoleControl_LIBRARY_DEFINED__ */

/* interface __MIDL_itf_xtfconsolecontrol_0000_0004 */
/* [local] */ 

HRESULT __stdcall XtfCreateConsoleControlClient( 
    /* [in] */ LPCWSTR pszAddress,
    /* [in] */ REFIID riid,
    /* [iid_is][out] */ void **ppvObject);

HRESULT __stdcall XtfCreateConsoleControlClientEx( 
    /* [in] */ LPCWSTR pszAddress,
    /* [in] */ INT32 timeoutMs,
    /* [in] */ REFIID riid,
    /* [iid_is][out] */ void **ppvObject);



extern RPC_IF_HANDLE __MIDL_itf_xtfconsolecontrol_0000_0004_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfconsolecontrol_0000_0004_v0_0_s_ifspec;

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif


