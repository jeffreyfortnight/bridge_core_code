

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

#ifndef __xtfdebugmonitor_h__
#define __xtfdebugmonitor_h__

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

/* Forward Declarations */ 

#ifndef __IXtfDebugMonitorCallback_FWD_DEFINED__
#define __IXtfDebugMonitorCallback_FWD_DEFINED__
typedef interface IXtfDebugMonitorCallback IXtfDebugMonitorCallback;

#endif 	/* __IXtfDebugMonitorCallback_FWD_DEFINED__ */


#ifndef __IXtfDebugMonitorClient_FWD_DEFINED__
#define __IXtfDebugMonitorClient_FWD_DEFINED__
typedef interface IXtfDebugMonitorClient IXtfDebugMonitorClient;

#endif 	/* __IXtfDebugMonitorClient_FWD_DEFINED__ */


#ifndef __XtfDebugMonitorClient_FWD_DEFINED__
#define __XtfDebugMonitorClient_FWD_DEFINED__

#ifdef __cplusplus
typedef class XtfDebugMonitorClient XtfDebugMonitorClient;
#else
typedef struct XtfDebugMonitorClient XtfDebugMonitorClient;
#endif /* __cplusplus */

#endif 	/* __XtfDebugMonitorClient_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"

#ifdef __cplusplus
extern "C"{
#endif 


/* interface __MIDL_itf_xtfdebugmonitor_0000_0000 */
/* [local] */ 

typedef /* [helpstring] */ DWORD XTF_DBGMON_START_FLAGS;

typedef /* [helpstring] */ DWORD XTF_DBGMON_STOP_FLAGS;

typedef /* [helpstring] */ struct XTF_OUTPUT_DEBUG_STRING_DATA
    {
    DWORD dwProcessId;
    LPCWSTR pszDbgStr;
    } 	XTF_OUTPUT_DEBUG_STRING_DATA;



extern RPC_IF_HANDLE __MIDL_itf_xtfdebugmonitor_0000_0000_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfdebugmonitor_0000_0000_v0_0_s_ifspec;

#ifndef __IXtfDebugMonitorCallback_INTERFACE_DEFINED__
#define __IXtfDebugMonitorCallback_INTERFACE_DEFINED__

/* interface IXtfDebugMonitorCallback */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfDebugMonitorCallback;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("D3BB643A-CB8E-4D00-9E90-2F146FC66CB0")
    IXtfDebugMonitorCallback : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE OnOutputDebugString( 
            /* [in] */ const XTF_OUTPUT_DEBUG_STRING_DATA *pData) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfDebugMonitorCallbackVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfDebugMonitorCallback * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfDebugMonitorCallback * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfDebugMonitorCallback * This);
        
        HRESULT ( STDMETHODCALLTYPE *OnOutputDebugString )( 
            IXtfDebugMonitorCallback * This,
            /* [in] */ const XTF_OUTPUT_DEBUG_STRING_DATA *pData);
        
        END_INTERFACE
    } IXtfDebugMonitorCallbackVtbl;

    interface IXtfDebugMonitorCallback
    {
        CONST_VTBL struct IXtfDebugMonitorCallbackVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfDebugMonitorCallback_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfDebugMonitorCallback_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfDebugMonitorCallback_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfDebugMonitorCallback_OnOutputDebugString(This,pData)	\
    ( (This)->lpVtbl -> OnOutputDebugString(This,pData) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfDebugMonitorCallback_INTERFACE_DEFINED__ */


#ifndef __IXtfDebugMonitorClient_INTERFACE_DEFINED__
#define __IXtfDebugMonitorClient_INTERFACE_DEFINED__

/* interface IXtfDebugMonitorClient */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfDebugMonitorClient;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("bfe738fb-5234-4494-bb92-43a7c920b983")
    IXtfDebugMonitorClient : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE Start( 
            /* [in] */ DWORD dwProcessId,
            /* [in] */ XTF_DBGMON_START_FLAGS dwFlags,
            /* [in] */ IXtfDebugMonitorCallback *pCallback) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Stop( 
            /* [in] */ DWORD dwProcessId,
            XTF_DBGMON_STOP_FLAGS dwFlags) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfDebugMonitorClientVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfDebugMonitorClient * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfDebugMonitorClient * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfDebugMonitorClient * This);
        
        HRESULT ( STDMETHODCALLTYPE *Start )( 
            IXtfDebugMonitorClient * This,
            /* [in] */ DWORD dwProcessId,
            /* [in] */ XTF_DBGMON_START_FLAGS dwFlags,
            /* [in] */ IXtfDebugMonitorCallback *pCallback);
        
        HRESULT ( STDMETHODCALLTYPE *Stop )( 
            IXtfDebugMonitorClient * This,
            /* [in] */ DWORD dwProcessId,
            XTF_DBGMON_STOP_FLAGS dwFlags);
        
        END_INTERFACE
    } IXtfDebugMonitorClientVtbl;

    interface IXtfDebugMonitorClient
    {
        CONST_VTBL struct IXtfDebugMonitorClientVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfDebugMonitorClient_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfDebugMonitorClient_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfDebugMonitorClient_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfDebugMonitorClient_Start(This,dwProcessId,dwFlags,pCallback)	\
    ( (This)->lpVtbl -> Start(This,dwProcessId,dwFlags,pCallback) ) 

#define IXtfDebugMonitorClient_Stop(This,dwProcessId,dwFlags)	\
    ( (This)->lpVtbl -> Stop(This,dwProcessId,dwFlags) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfDebugMonitorClient_INTERFACE_DEFINED__ */



#ifndef __XtfDebugMonitor_LIBRARY_DEFINED__
#define __XtfDebugMonitor_LIBRARY_DEFINED__

/* library XtfDebugMonitor */
/* [version][uuid] */ 


EXTERN_C const IID LIBID_XtfDebugMonitor;

EXTERN_C const CLSID CLSID_XtfDebugMonitorClient;

#ifdef __cplusplus

class DECLSPEC_UUID("F2917415-57D1-4D21-AAE3-693FB02EA0AA")
XtfDebugMonitorClient;
#endif
#endif /* __XtfDebugMonitor_LIBRARY_DEFINED__ */

/* interface __MIDL_itf_xtfdebugmonitor_0000_0003 */
/* [local] */ 

HRESULT __stdcall XtfCreateDebugMonitorClient( 
    /* [in] */ LPCWSTR pszAddress,
    /* [in] */ REFIID riid,
    /* [iid_is][out] */ void **ppvObject);



extern RPC_IF_HANDLE __MIDL_itf_xtfdebugmonitor_0000_0003_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfdebugmonitor_0000_0003_v0_0_s_ifspec;

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif


