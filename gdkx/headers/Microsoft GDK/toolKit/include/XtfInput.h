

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

#ifndef __xtfinput_h__
#define __xtfinput_h__

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

/* Forward Declarations */ 

#ifndef __IXtfInputClient_FWD_DEFINED__
#define __IXtfInputClient_FWD_DEFINED__
typedef interface IXtfInputClient IXtfInputClient;

#endif 	/* __IXtfInputClient_FWD_DEFINED__ */


#ifndef __XtfInputClient_FWD_DEFINED__
#define __XtfInputClient_FWD_DEFINED__

#ifdef __cplusplus
typedef class XtfInputClient XtfInputClient;
#else
typedef struct XtfInputClient XtfInputClient;
#endif /* __cplusplus */

#endif 	/* __XtfInputClient_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"

#ifdef __cplusplus
extern "C"{
#endif 


/* interface __MIDL_itf_xtfinput_0000_0000 */
/* [local] */ 


#pragma pack(1)
typedef 
enum GAMEPAD_BUTTONS
    {
        RIGHT_THUMBSTICK	= 0x8000,
        LEFT_THUMBSTICK	= 0x4000,
        RIGHT_SHOULDER	= 0x2000,
        LEFT_SHOULDER	= 0x1000,
        DPAD_RIGHT	= 0x800,
        DPAD_LEFT	= 0x400,
        DPAD_DOWN	= 0x200,
        DPAD_UP	= 0x100,
        Y	= 0x80,
        X	= 0x40,
        B	= 0x20,
        A	= 0x10,
        VIEW	= 0x8,
        MENU	= 0x4,
        NEXUS	= 0x2,
        ENROLL	= 0x1,
        NONE	= 0
    } 	GAMEPAD_BUTTONS;

typedef enum GAMEPAD_BUTTONS *PGAMEPAD_BUTTONS;

typedef 
enum GAMEPAD_MORE_BUTTONS
    {
        SHARE	= 0x1
    } 	GAMEPAD_MORE_BUTTONS;

typedef enum GAMEPAD_MORE_BUTTONS *PGAMEPAD_MORE_BUTTONS;

typedef struct GAMEPAD_REPORT
    {
    UINT16 Buttons;
    UINT16 LeftTrigger;
    UINT16 RightTrigger;
    INT16 LeftThumbstickX;
    INT16 LeftThumbstickY;
    INT16 RightThumbstickX;
    INT16 RightThumbstickY;
    } 	GAMEPAD_REPORT;

typedef struct GAMEPAD_REPORT *PGAMEPAD_REPORT;

typedef struct GAMEPAD_REPORT_EX
    {
    UINT16 Buttons;
    UINT16 LeftTrigger;
    UINT16 RightTrigger;
    INT16 LeftThumbstickX;
    INT16 LeftThumbstickY;
    INT16 RightThumbstickX;
    INT16 RightThumbstickY;
    UINT32 MoreButtons;
    } 	GAMEPAD_REPORT_EX;

typedef struct GAMEPAD_REPORT_EX *PGAMEPAD_REPORT_EX;

typedef struct GAMEPAD_VIBRATION
    {
    ULONG64 ControllerId;
    BYTE LeftImpulsePercent;
    BYTE RightImpulsePercent;
    BYTE LeftRumblePercent;
    BYTE RightRumblePercent;
    } 	GAMEPAD_VIBRATION;



extern RPC_IF_HANDLE __MIDL_itf_xtfinput_0000_0000_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfinput_0000_0000_v0_0_s_ifspec;

#ifndef __IXtfInputClient_INTERFACE_DEFINED__
#define __IXtfInputClient_INTERFACE_DEFINED__

/* interface IXtfInputClient */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfInputClient;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("167B5DB0-F32C-487C-AEFD-8AF3DA6284FA")
    IXtfInputClient : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE ConnectGamepad( 
            /* [out] */ UINT64 *pControllerId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE DisconnectAllGamepads( void) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE DisconnectGamepad( 
            /* [in] */ UINT64 controllerId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SendGamepadReport( 
            /* [in] */ UINT64 controllerId,
            /* [in] */ GAMEPAD_REPORT report) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SendGamepadReportEx( 
            /* [in] */ UINT64 controllerId,
            /* [in] */ GAMEPAD_REPORT_EX report) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SendGamepadReportWithAudio( 
            /* [in] */ UINT64 controllerId,
            /* [in] */ GAMEPAD_REPORT_EX report,
            /* [in] */ INT32 audioType,
            /* [optional][in] */ SAFEARRAY * audioData) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfInputClientVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfInputClient * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfInputClient * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfInputClient * This);
        
        HRESULT ( STDMETHODCALLTYPE *ConnectGamepad )( 
            IXtfInputClient * This,
            /* [out] */ UINT64 *pControllerId);
        
        HRESULT ( STDMETHODCALLTYPE *DisconnectAllGamepads )( 
            IXtfInputClient * This);
        
        HRESULT ( STDMETHODCALLTYPE *DisconnectGamepad )( 
            IXtfInputClient * This,
            /* [in] */ UINT64 controllerId);
        
        HRESULT ( STDMETHODCALLTYPE *SendGamepadReport )( 
            IXtfInputClient * This,
            /* [in] */ UINT64 controllerId,
            /* [in] */ GAMEPAD_REPORT report);
        
        HRESULT ( STDMETHODCALLTYPE *SendGamepadReportEx )( 
            IXtfInputClient * This,
            /* [in] */ UINT64 controllerId,
            /* [in] */ GAMEPAD_REPORT_EX report);
        
        HRESULT ( STDMETHODCALLTYPE *SendGamepadReportWithAudio )( 
            IXtfInputClient * This,
            /* [in] */ UINT64 controllerId,
            /* [in] */ GAMEPAD_REPORT_EX report,
            /* [in] */ INT32 audioType,
            /* [optional][in] */ SAFEARRAY * audioData);
        
        END_INTERFACE
    } IXtfInputClientVtbl;

    interface IXtfInputClient
    {
        CONST_VTBL struct IXtfInputClientVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfInputClient_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfInputClient_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfInputClient_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfInputClient_ConnectGamepad(This,pControllerId)	\
    ( (This)->lpVtbl -> ConnectGamepad(This,pControllerId) ) 

#define IXtfInputClient_DisconnectAllGamepads(This)	\
    ( (This)->lpVtbl -> DisconnectAllGamepads(This) ) 

#define IXtfInputClient_DisconnectGamepad(This,controllerId)	\
    ( (This)->lpVtbl -> DisconnectGamepad(This,controllerId) ) 

#define IXtfInputClient_SendGamepadReport(This,controllerId,report)	\
    ( (This)->lpVtbl -> SendGamepadReport(This,controllerId,report) ) 

#define IXtfInputClient_SendGamepadReportEx(This,controllerId,report)	\
    ( (This)->lpVtbl -> SendGamepadReportEx(This,controllerId,report) ) 

#define IXtfInputClient_SendGamepadReportWithAudio(This,controllerId,report,audioType,audioData)	\
    ( (This)->lpVtbl -> SendGamepadReportWithAudio(This,controllerId,report,audioType,audioData) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfInputClient_INTERFACE_DEFINED__ */



#ifndef __XtfInput_LIBRARY_DEFINED__
#define __XtfInput_LIBRARY_DEFINED__

/* library XtfInput */
/* [version][uuid] */ 


EXTERN_C const IID LIBID_XtfInput;

EXTERN_C const CLSID CLSID_XtfInputClient;

#ifdef __cplusplus

class DECLSPEC_UUID("D14FC4FC-A676-4AFD-81F5-29D4008F8960")
XtfInputClient;
#endif
#endif /* __XtfInput_LIBRARY_DEFINED__ */

/* interface __MIDL_itf_xtfinput_0000_0002 */
/* [local] */ 

HRESULT __stdcall XtfCreateInputClient( 
    /* [in] */ LPCWSTR pszAddress,
    /* [in] */ REFIID riid,
    /* [iid_is][out] */ void **ppvObject);


#pragma pack()


extern RPC_IF_HANDLE __MIDL_itf_xtfinput_0000_0002_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfinput_0000_0002_v0_0_s_ifspec;

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif


