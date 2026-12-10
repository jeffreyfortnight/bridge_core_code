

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

#ifndef __xtfremoterun_h__
#define __xtfremoterun_h__

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

/* Forward Declarations */ 

#ifndef __IXtfRemoteRunCallback_FWD_DEFINED__
#define __IXtfRemoteRunCallback_FWD_DEFINED__
typedef interface IXtfRemoteRunCallback IXtfRemoteRunCallback;

#endif 	/* __IXtfRemoteRunCallback_FWD_DEFINED__ */


#ifndef __IXtfRemoteRunClient_FWD_DEFINED__
#define __IXtfRemoteRunClient_FWD_DEFINED__
typedef interface IXtfRemoteRunClient IXtfRemoteRunClient;

#endif 	/* __IXtfRemoteRunClient_FWD_DEFINED__ */


#ifndef __XtfRemoteRunClient_FWD_DEFINED__
#define __XtfRemoteRunClient_FWD_DEFINED__

#ifdef __cplusplus
typedef class XtfRemoteRunClient XtfRemoteRunClient;
#else
typedef struct XtfRemoteRunClient XtfRemoteRunClient;
#endif /* __cplusplus */

#endif 	/* __XtfRemoteRunClient_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"

#ifdef __cplusplus
extern "C"{
#endif 


/* interface __MIDL_itf_xtfremoterun_0000_0000 */
/* [local] */ 

#define	XTFRUN_WAIT	( 0x1 )

#define	XTFRUN_GUEST_USER	( 0x2 )

#define	XTFRUN_USE_TOOLS_JOB	( 0x4 )

#define	XTFRUN_REDIRECT_INPUT	( 0x80000000 )

#define	XTFRUN_REDIRECT_OUTPUT	( 0x40000000 )

#define	XTFRUN_REDIRECT_BOTH	( ( XTFRUN_REDIRECT_INPUT | XTFRUN_REDIRECT_OUTPUT )  )

#define	XTFRUN_MASK	( ( ( ( XTFRUN_WAIT | XTFRUN_GUEST_USER )  | XTFRUN_USE_TOOLS_JOB )  | XTFRUN_REDIRECT_BOTH )  )

#define	XTFRUN_DEFAULT_PERIOD	( 100 )



extern RPC_IF_HANDLE __MIDL_itf_xtfremoterun_0000_0000_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfremoterun_0000_0000_v0_0_s_ifspec;

#ifndef __IXtfRemoteRunCallback_INTERFACE_DEFINED__
#define __IXtfRemoteRunCallback_INTERFACE_DEFINED__

/* interface IXtfRemoteRunCallback */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfRemoteRunCallback;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("C02ACC82-F073-4B89-9F44-88547F9F891F")
    IXtfRemoteRunCallback : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE Input( 
            /* [out] */ LPBSTR pbstrText) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Output( 
            /* [in] */ LPCWSTR pszText) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfRemoteRunCallbackVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfRemoteRunCallback * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfRemoteRunCallback * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfRemoteRunCallback * This);
        
        HRESULT ( STDMETHODCALLTYPE *Input )( 
            IXtfRemoteRunCallback * This,
            /* [out] */ LPBSTR pbstrText);
        
        HRESULT ( STDMETHODCALLTYPE *Output )( 
            IXtfRemoteRunCallback * This,
            /* [in] */ LPCWSTR pszText);
        
        END_INTERFACE
    } IXtfRemoteRunCallbackVtbl;

    interface IXtfRemoteRunCallback
    {
        CONST_VTBL struct IXtfRemoteRunCallbackVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfRemoteRunCallback_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfRemoteRunCallback_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfRemoteRunCallback_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfRemoteRunCallback_Input(This,pbstrText)	\
    ( (This)->lpVtbl -> Input(This,pbstrText) ) 

#define IXtfRemoteRunCallback_Output(This,pszText)	\
    ( (This)->lpVtbl -> Output(This,pszText) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfRemoteRunCallback_INTERFACE_DEFINED__ */


#ifndef __IXtfRemoteRunClient_INTERFACE_DEFINED__
#define __IXtfRemoteRunClient_INTERFACE_DEFINED__

/* interface IXtfRemoteRunClient */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfRemoteRunClient;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("9C95EBA2-9114-4F58-9F49-FBFFA2363D77")
    IXtfRemoteRunClient : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE Run( 
            /* [in] */ LPCWSTR pszCommandLine,
            /* [in] */ LPCWSTR pszWorkingDirectory,
            /* [in] */ DWORD dwFlags,
            /* [in] */ DWORD dwPeriod,
            /* [in] */ IXtfRemoteRunCallback *pCallback) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfRemoteRunClientVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfRemoteRunClient * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfRemoteRunClient * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfRemoteRunClient * This);
        
        HRESULT ( STDMETHODCALLTYPE *Run )( 
            IXtfRemoteRunClient * This,
            /* [in] */ LPCWSTR pszCommandLine,
            /* [in] */ LPCWSTR pszWorkingDirectory,
            /* [in] */ DWORD dwFlags,
            /* [in] */ DWORD dwPeriod,
            /* [in] */ IXtfRemoteRunCallback *pCallback);
        
        END_INTERFACE
    } IXtfRemoteRunClientVtbl;

    interface IXtfRemoteRunClient
    {
        CONST_VTBL struct IXtfRemoteRunClientVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfRemoteRunClient_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfRemoteRunClient_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfRemoteRunClient_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfRemoteRunClient_Run(This,pszCommandLine,pszWorkingDirectory,dwFlags,dwPeriod,pCallback)	\
    ( (This)->lpVtbl -> Run(This,pszCommandLine,pszWorkingDirectory,dwFlags,dwPeriod,pCallback) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfRemoteRunClient_INTERFACE_DEFINED__ */



#ifndef __XtfRemoteRun_LIBRARY_DEFINED__
#define __XtfRemoteRun_LIBRARY_DEFINED__

/* library XtfRemoteRun */
/* [version][uuid] */ 


EXTERN_C const IID LIBID_XtfRemoteRun;

EXTERN_C const CLSID CLSID_XtfRemoteRunClient;

#ifdef __cplusplus

class DECLSPEC_UUID("3AA03F5F-6B0E-45E6-A299-69AE8273208E")
XtfRemoteRunClient;
#endif
#endif /* __XtfRemoteRun_LIBRARY_DEFINED__ */

/* interface __MIDL_itf_xtfremoterun_0000_0003 */
/* [local] */ 

HRESULT __stdcall XtfCreateRemoteRunClient( 
    /* [in] */ LPCWSTR pszAddress,
    /* [in] */ REFIID riid,
    /* [iid_is][out] */ void **ppvObject);



extern RPC_IF_HANDLE __MIDL_itf_xtfremoterun_0000_0003_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfremoterun_0000_0003_v0_0_s_ifspec;

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif


