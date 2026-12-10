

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

#ifndef __xtfconsolemanager_h__
#define __xtfconsolemanager_h__

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

/* Forward Declarations */ 

#ifndef __IXtfConsoleManagerCallback_FWD_DEFINED__
#define __IXtfConsoleManagerCallback_FWD_DEFINED__
typedef interface IXtfConsoleManagerCallback IXtfConsoleManagerCallback;

#endif 	/* __IXtfConsoleManagerCallback_FWD_DEFINED__ */


#ifndef __IXtfEnumerateConsolesCallback_FWD_DEFINED__
#define __IXtfEnumerateConsolesCallback_FWD_DEFINED__
typedef interface IXtfEnumerateConsolesCallback IXtfEnumerateConsolesCallback;

#endif 	/* __IXtfEnumerateConsolesCallback_FWD_DEFINED__ */


#ifndef __IXtfConsoleManager_FWD_DEFINED__
#define __IXtfConsoleManager_FWD_DEFINED__
typedef interface IXtfConsoleManager IXtfConsoleManager;

#endif 	/* __IXtfConsoleManager_FWD_DEFINED__ */


#ifndef __XtfConsoleManagement_FWD_DEFINED__
#define __XtfConsoleManagement_FWD_DEFINED__

#ifdef __cplusplus
typedef class XtfConsoleManagement XtfConsoleManagement;
#else
typedef struct XtfConsoleManagement XtfConsoleManagement;
#endif /* __cplusplus */

#endif 	/* __XtfConsoleManagement_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"

#ifdef __cplusplus
extern "C"{
#endif 


/* interface __MIDL_itf_xtfconsolemanager_0000_0000 */
/* [local] */ 

typedef /* [helpstring] */ DWORD XTF_ADD_CONSOLE_FLAGS;

/* [helpstring] */ #define	XTF_ADD_CONSOLE_FLAGS_NONE	( 0 )

/* [helpstring] */ #define	XTF_ADD_CONSOLE_FLAGS_SETDEFAULT	( 0x1 )

typedef struct _XTFCONSOLEDATA
    {
    BSTR bstrAlias;
    BSTR bstrAddress;
    } 	XTFCONSOLEDATA;

typedef struct _XTFCONSOLEDATA *PXTFCONSOLEDATA;



extern RPC_IF_HANDLE __MIDL_itf_xtfconsolemanager_0000_0000_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfconsolemanager_0000_0000_v0_0_s_ifspec;

#ifndef __IXtfConsoleManagerCallback_INTERFACE_DEFINED__
#define __IXtfConsoleManagerCallback_INTERFACE_DEFINED__

/* interface IXtfConsoleManagerCallback */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfConsoleManagerCallback;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("B99F351C-737E-45C9-AC58-AB8348BAC658")
    IXtfConsoleManagerCallback : public IUnknown
    {
    public:
        virtual void STDMETHODCALLTYPE OnAddConsole( 
            /* [in] */ const XTFCONSOLEDATA *pConsoleData) = 0;
        
        virtual void STDMETHODCALLTYPE OnRemoveConsole( 
            /* [in] */ const XTFCONSOLEDATA *pConsoleData) = 0;
        
        virtual void STDMETHODCALLTYPE OnChangedDefaultConsole( 
            /* [in] */ const XTFCONSOLEDATA *pConsoleData) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfConsoleManagerCallbackVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfConsoleManagerCallback * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfConsoleManagerCallback * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfConsoleManagerCallback * This);
        
        void ( STDMETHODCALLTYPE *OnAddConsole )( 
            IXtfConsoleManagerCallback * This,
            /* [in] */ const XTFCONSOLEDATA *pConsoleData);
        
        void ( STDMETHODCALLTYPE *OnRemoveConsole )( 
            IXtfConsoleManagerCallback * This,
            /* [in] */ const XTFCONSOLEDATA *pConsoleData);
        
        void ( STDMETHODCALLTYPE *OnChangedDefaultConsole )( 
            IXtfConsoleManagerCallback * This,
            /* [in] */ const XTFCONSOLEDATA *pConsoleData);
        
        END_INTERFACE
    } IXtfConsoleManagerCallbackVtbl;

    interface IXtfConsoleManagerCallback
    {
        CONST_VTBL struct IXtfConsoleManagerCallbackVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfConsoleManagerCallback_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfConsoleManagerCallback_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfConsoleManagerCallback_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfConsoleManagerCallback_OnAddConsole(This,pConsoleData)	\
    ( (This)->lpVtbl -> OnAddConsole(This,pConsoleData) ) 

#define IXtfConsoleManagerCallback_OnRemoveConsole(This,pConsoleData)	\
    ( (This)->lpVtbl -> OnRemoveConsole(This,pConsoleData) ) 

#define IXtfConsoleManagerCallback_OnChangedDefaultConsole(This,pConsoleData)	\
    ( (This)->lpVtbl -> OnChangedDefaultConsole(This,pConsoleData) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfConsoleManagerCallback_INTERFACE_DEFINED__ */


#ifndef __IXtfEnumerateConsolesCallback_INTERFACE_DEFINED__
#define __IXtfEnumerateConsolesCallback_INTERFACE_DEFINED__

/* interface IXtfEnumerateConsolesCallback */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfEnumerateConsolesCallback;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("99D2186E-4425-4A24-A1A3-B1EF1B095EBE")
    IXtfEnumerateConsolesCallback : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE OnConsoleFound( 
            /* [in] */ const XTFCONSOLEDATA *pConsoleData) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfEnumerateConsolesCallbackVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfEnumerateConsolesCallback * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfEnumerateConsolesCallback * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfEnumerateConsolesCallback * This);
        
        HRESULT ( STDMETHODCALLTYPE *OnConsoleFound )( 
            IXtfEnumerateConsolesCallback * This,
            /* [in] */ const XTFCONSOLEDATA *pConsoleData);
        
        END_INTERFACE
    } IXtfEnumerateConsolesCallbackVtbl;

    interface IXtfEnumerateConsolesCallback
    {
        CONST_VTBL struct IXtfEnumerateConsolesCallbackVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfEnumerateConsolesCallback_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfEnumerateConsolesCallback_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfEnumerateConsolesCallback_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfEnumerateConsolesCallback_OnConsoleFound(This,pConsoleData)	\
    ( (This)->lpVtbl -> OnConsoleFound(This,pConsoleData) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfEnumerateConsolesCallback_INTERFACE_DEFINED__ */


#ifndef __IXtfConsoleManager_INTERFACE_DEFINED__
#define __IXtfConsoleManager_INTERFACE_DEFINED__

/* interface IXtfConsoleManager */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfConsoleManager;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("3EC6B65D-1558-4FB2-B0AA-2C70CF6C830A")
    IXtfConsoleManager : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE AddConsole( 
            /* [in] */ LPCWSTR pszAlias,
            /* [in] */ LPCWSTR pszAddress,
            /* [in] */ XTF_ADD_CONSOLE_FLAGS dwFlags) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE RemoveConsole( 
            /* [in] */ LPCWSTR pszAlias) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetConsole( 
            /* [in] */ LPCWSTR pszAlias,
            /* [retval][out] */ PXTFCONSOLEDATA pConsoleData) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE EnumerateConsoles( 
            /* [in] */ IXtfEnumerateConsolesCallback *pCallback) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SetDefaultConsole( 
            /* [in] */ LPCWSTR pszAlias) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetDefaultConsole( 
            /* [retval][out] */ PXTFCONSOLEDATA pConsoleData) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SetDefaultConsoleMAC( 
            /* [in] */ LPCWSTR pszMacAddress) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetDefaultConsoleMAC( 
            /* [retval][out] */ LPBSTR pbstrMacAddress) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfConsoleManagerVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfConsoleManager * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfConsoleManager * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfConsoleManager * This);
        
        HRESULT ( STDMETHODCALLTYPE *AddConsole )( 
            IXtfConsoleManager * This,
            /* [in] */ LPCWSTR pszAlias,
            /* [in] */ LPCWSTR pszAddress,
            /* [in] */ XTF_ADD_CONSOLE_FLAGS dwFlags);
        
        HRESULT ( STDMETHODCALLTYPE *RemoveConsole )( 
            IXtfConsoleManager * This,
            /* [in] */ LPCWSTR pszAlias);
        
        HRESULT ( STDMETHODCALLTYPE *GetConsole )( 
            IXtfConsoleManager * This,
            /* [in] */ LPCWSTR pszAlias,
            /* [retval][out] */ PXTFCONSOLEDATA pConsoleData);
        
        HRESULT ( STDMETHODCALLTYPE *EnumerateConsoles )( 
            IXtfConsoleManager * This,
            /* [in] */ IXtfEnumerateConsolesCallback *pCallback);
        
        HRESULT ( STDMETHODCALLTYPE *SetDefaultConsole )( 
            IXtfConsoleManager * This,
            /* [in] */ LPCWSTR pszAlias);
        
        HRESULT ( STDMETHODCALLTYPE *GetDefaultConsole )( 
            IXtfConsoleManager * This,
            /* [retval][out] */ PXTFCONSOLEDATA pConsoleData);
        
        HRESULT ( STDMETHODCALLTYPE *SetDefaultConsoleMAC )( 
            IXtfConsoleManager * This,
            /* [in] */ LPCWSTR pszMacAddress);
        
        HRESULT ( STDMETHODCALLTYPE *GetDefaultConsoleMAC )( 
            IXtfConsoleManager * This,
            /* [retval][out] */ LPBSTR pbstrMacAddress);
        
        END_INTERFACE
    } IXtfConsoleManagerVtbl;

    interface IXtfConsoleManager
    {
        CONST_VTBL struct IXtfConsoleManagerVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfConsoleManager_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfConsoleManager_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfConsoleManager_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfConsoleManager_AddConsole(This,pszAlias,pszAddress,dwFlags)	\
    ( (This)->lpVtbl -> AddConsole(This,pszAlias,pszAddress,dwFlags) ) 

#define IXtfConsoleManager_RemoveConsole(This,pszAlias)	\
    ( (This)->lpVtbl -> RemoveConsole(This,pszAlias) ) 

#define IXtfConsoleManager_GetConsole(This,pszAlias,pConsoleData)	\
    ( (This)->lpVtbl -> GetConsole(This,pszAlias,pConsoleData) ) 

#define IXtfConsoleManager_EnumerateConsoles(This,pCallback)	\
    ( (This)->lpVtbl -> EnumerateConsoles(This,pCallback) ) 

#define IXtfConsoleManager_SetDefaultConsole(This,pszAlias)	\
    ( (This)->lpVtbl -> SetDefaultConsole(This,pszAlias) ) 

#define IXtfConsoleManager_GetDefaultConsole(This,pConsoleData)	\
    ( (This)->lpVtbl -> GetDefaultConsole(This,pConsoleData) ) 

#define IXtfConsoleManager_SetDefaultConsoleMAC(This,pszMacAddress)	\
    ( (This)->lpVtbl -> SetDefaultConsoleMAC(This,pszMacAddress) ) 

#define IXtfConsoleManager_GetDefaultConsoleMAC(This,pbstrMacAddress)	\
    ( (This)->lpVtbl -> GetDefaultConsoleMAC(This,pbstrMacAddress) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfConsoleManager_INTERFACE_DEFINED__ */



#ifndef __XtfConsoleManagement_LIBRARY_DEFINED__
#define __XtfConsoleManagement_LIBRARY_DEFINED__

/* library XtfConsoleManagement */
/* [version][uuid] */ 


EXTERN_C const IID LIBID_XtfConsoleManagement;

EXTERN_C const CLSID CLSID_XtfConsoleManagement;

#ifdef __cplusplus

class DECLSPEC_UUID("E026635F-D3DE-419E-BA91-F7C90ACE5C56")
XtfConsoleManagement;
#endif
#endif /* __XtfConsoleManagement_LIBRARY_DEFINED__ */

/* interface __MIDL_itf_xtfconsolemanager_0000_0004 */
/* [local] */ 

HRESULT __stdcall XtfCreateConsoleManager( 
    /* [in] */ IXtfConsoleManagerCallback *pCallback,
    /* [in] */ REFIID riid,
    /* [iid_is][out] */ void **ppvObject);

/* [helpstring] */ HRESULT __stdcall XtfGetDefaultAddress( 
    /* [retval][out] */ LPBSTR pbstrAddress);

#define XTF_PRIVATEORDINAL_XTFGETDEFAULTADDRESS          MAKEINTRESOURCEA(10)


extern RPC_IF_HANDLE __MIDL_itf_xtfconsolemanager_0000_0004_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfconsolemanager_0000_0004_v0_0_s_ifspec;

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif


