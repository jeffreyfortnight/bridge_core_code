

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

#ifndef __xtfapplication_h__
#define __xtfapplication_h__

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

/* Forward Declarations */ 

#ifndef __IXtfDeployCallback_FWD_DEFINED__
#define __IXtfDeployCallback_FWD_DEFINED__
typedef interface IXtfDeployCallback IXtfDeployCallback;

#endif 	/* __IXtfDeployCallback_FWD_DEFINED__ */


#ifndef __IXtfApplicationClient_FWD_DEFINED__
#define __IXtfApplicationClient_FWD_DEFINED__
typedef interface IXtfApplicationClient IXtfApplicationClient;

#endif 	/* __IXtfApplicationClient_FWD_DEFINED__ */


#ifndef __XtfApplication_FWD_DEFINED__
#define __XtfApplication_FWD_DEFINED__

#ifdef __cplusplus
typedef class XtfApplication XtfApplication;
#else
typedef struct XtfApplication XtfApplication;
#endif /* __cplusplus */

#endif 	/* __XtfApplication_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"

#ifdef __cplusplus
extern "C"{
#endif 


#ifndef __IXtfDeployCallback_INTERFACE_DEFINED__
#define __IXtfDeployCallback_INTERFACE_DEFINED__

/* interface IXtfDeployCallback */
/* [helpstring][uuid][local][object] */ 


EXTERN_C const IID IID_IXtfDeployCallback;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("3BAFB033-0620-4500-B2C0-7E2BA1EA34E2")
    IXtfDeployCallback : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE OnDeployInitialized( void) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE OnDeployChangeEvaluation( 
            /* [in] */ ULONGLONG ullFilesProcessed,
            /* [in] */ ULONGLONG ullTotalFiles) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE OnDeployMetrics( 
            /* [in] */ ULONGLONG ullTotalFiles,
            /* [in] */ ULONGLONG ullTotalBytes) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE OnDeployFileProgress( 
            /* [in] */ LPCWSTR pszFilePath,
            /* [in] */ ULONGLONG ullBytesTransferred,
            /* [in] */ ULONGLONG ullFileSize) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE OnDeployExtraFileRemoved( 
            /* [in] */ LPCWSTR pszFilePath) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE OnDeployExtraFileDetected( 
            /* [in] */ LPCWSTR pszFilePath) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE OnDeployError( 
            /* [in] */ HRESULT hrError) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfDeployCallbackVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfDeployCallback * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfDeployCallback * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfDeployCallback * This);
        
        HRESULT ( STDMETHODCALLTYPE *OnDeployInitialized )( 
            IXtfDeployCallback * This);
        
        HRESULT ( STDMETHODCALLTYPE *OnDeployChangeEvaluation )( 
            IXtfDeployCallback * This,
            /* [in] */ ULONGLONG ullFilesProcessed,
            /* [in] */ ULONGLONG ullTotalFiles);
        
        HRESULT ( STDMETHODCALLTYPE *OnDeployMetrics )( 
            IXtfDeployCallback * This,
            /* [in] */ ULONGLONG ullTotalFiles,
            /* [in] */ ULONGLONG ullTotalBytes);
        
        HRESULT ( STDMETHODCALLTYPE *OnDeployFileProgress )( 
            IXtfDeployCallback * This,
            /* [in] */ LPCWSTR pszFilePath,
            /* [in] */ ULONGLONG ullBytesTransferred,
            /* [in] */ ULONGLONG ullFileSize);
        
        HRESULT ( STDMETHODCALLTYPE *OnDeployExtraFileRemoved )( 
            IXtfDeployCallback * This,
            /* [in] */ LPCWSTR pszFilePath);
        
        HRESULT ( STDMETHODCALLTYPE *OnDeployExtraFileDetected )( 
            IXtfDeployCallback * This,
            /* [in] */ LPCWSTR pszFilePath);
        
        HRESULT ( STDMETHODCALLTYPE *OnDeployError )( 
            IXtfDeployCallback * This,
            /* [in] */ HRESULT hrError);
        
        END_INTERFACE
    } IXtfDeployCallbackVtbl;

    interface IXtfDeployCallback
    {
        CONST_VTBL struct IXtfDeployCallbackVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfDeployCallback_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfDeployCallback_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfDeployCallback_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfDeployCallback_OnDeployInitialized(This)	\
    ( (This)->lpVtbl -> OnDeployInitialized(This) ) 

#define IXtfDeployCallback_OnDeployChangeEvaluation(This,ullFilesProcessed,ullTotalFiles)	\
    ( (This)->lpVtbl -> OnDeployChangeEvaluation(This,ullFilesProcessed,ullTotalFiles) ) 

#define IXtfDeployCallback_OnDeployMetrics(This,ullTotalFiles,ullTotalBytes)	\
    ( (This)->lpVtbl -> OnDeployMetrics(This,ullTotalFiles,ullTotalBytes) ) 

#define IXtfDeployCallback_OnDeployFileProgress(This,pszFilePath,ullBytesTransferred,ullFileSize)	\
    ( (This)->lpVtbl -> OnDeployFileProgress(This,pszFilePath,ullBytesTransferred,ullFileSize) ) 

#define IXtfDeployCallback_OnDeployExtraFileRemoved(This,pszFilePath)	\
    ( (This)->lpVtbl -> OnDeployExtraFileRemoved(This,pszFilePath) ) 

#define IXtfDeployCallback_OnDeployExtraFileDetected(This,pszFilePath)	\
    ( (This)->lpVtbl -> OnDeployExtraFileDetected(This,pszFilePath) ) 

#define IXtfDeployCallback_OnDeployError(This,hrError)	\
    ( (This)->lpVtbl -> OnDeployError(This,hrError) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfDeployCallback_INTERFACE_DEFINED__ */


#ifndef __IXtfApplicationClient_INTERFACE_DEFINED__
#define __IXtfApplicationClient_INTERFACE_DEFINED__

/* interface IXtfApplicationClient */
/* [helpstring][uuid][local][object] */ 


EXTERN_C const IID IID_IXtfApplicationClient;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("F76804C6-9572-460B-9AA4-2E093310AAA1")
    IXtfApplicationClient : public IUnknown
    {
    public:
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE Deploy( 
            /* [in] */ LPCWSTR pszDeployFilepath,
            /* [in] */ BOOL fRemoveExtraFiles,
            /* [in] */ IXtfDeployCallback *pCallback,
            /* [out] */ BOOL *pfCanceled,
            /* [out] */ int *pdwResult,
            /* [out] */ LPBSTR pbstrPackageFullName,
            /* [retval][out] */ LPBSTR pbstrAumidJson) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE DeployToTitleScratch( 
            /* [in] */ LPCWSTR pszDeployFilepath,
            /* [in] */ LPCWSTR pszTitleScratchRelativePath,
            /* [in] */ BOOL fRemoveExtraFiles,
            /* [in] */ IXtfDeployCallback *pCallback,
            /* [out] */ BOOL *pfCanceled,
            /* [out] */ int *pdwResult,
            /* [out] */ LPBSTR pbstrPackageFullName,
            /* [retval][out] */ LPBSTR pbstrAumidJson) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE Launch( 
            /* [in] */ LPCWSTR pszAumid) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE Uninstall( 
            /* [in] */ LPCWSTR pszPackageMoniker) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE GetInstalled( 
            /* [retval][out] */ LPBSTR pbstrAppList) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE GetDlc( 
            /* [retval][out] */ LPBSTR pbstrDlcList) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE QueryExecutionState( 
            /* [in] */ LPCWSTR pszPackageMoniker,
            /* [retval][out] */ DWORD *dwState) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Suspend( 
            /* [in] */ LPCWSTR pszPackageMoniker,
            /* [in] */ BOOL fAsDebugger) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Resume( 
            /* [in] */ LPCWSTR pszPackageMoniker) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Terminate( 
            /* [in] */ LPCWSTR pszPackageMoniker) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE DebugEnable( 
            /* [in] */ LPCWSTR pszPackageMoniker,
            /* [in] */ BOOL fEnable) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Constrain( 
            /* [in] */ LPCWSTR pszPackageMoniker) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Unconstrain( 
            /* [in] */ LPCWSTR pszPackageMoniker) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Snap( 
            /* [in] */ LPCWSTR pszAumidOrCommand) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE EnableGlobalOption( 
            /* [in] */ LPCWSTR pszOption,
            /* [optional][in] */ LPCWSTR pszValue) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE SetDefaultApp( 
            /* [in] */ LPCWSTR pszTitleId,
            /* [optional][in] */ LPCWSTR pszAumid) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE MarkAppAsProvisioned( 
            /* [in] */ LPCWSTR pszPackageMoniker) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE DeployEx( 
            /* [in] */ LPCWSTR pszDeployFilepath,
            /* [in] */ int deployTarget,
            /* [in] */ BOOL fRemoveExtraFiles,
            /* [in] */ IXtfDeployCallback *pCallback,
            /* [out] */ BOOL *pfCanceled,
            /* [out] */ int *pdwResult,
            /* [out] */ LPBSTR pbstrPackageFullName,
            /* [retval][out] */ LPBSTR pbstrAumidJson) = 0;
        
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE DebugQuery( 
            /* [in] */ LPCWSTR pszPackageMoniker,
            /* [retval][out] */ BOOL *pfEnabled) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfApplicationClientVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfApplicationClient * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfApplicationClient * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfApplicationClient * This);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *Deploy )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszDeployFilepath,
            /* [in] */ BOOL fRemoveExtraFiles,
            /* [in] */ IXtfDeployCallback *pCallback,
            /* [out] */ BOOL *pfCanceled,
            /* [out] */ int *pdwResult,
            /* [out] */ LPBSTR pbstrPackageFullName,
            /* [retval][out] */ LPBSTR pbstrAumidJson);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *DeployToTitleScratch )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszDeployFilepath,
            /* [in] */ LPCWSTR pszTitleScratchRelativePath,
            /* [in] */ BOOL fRemoveExtraFiles,
            /* [in] */ IXtfDeployCallback *pCallback,
            /* [out] */ BOOL *pfCanceled,
            /* [out] */ int *pdwResult,
            /* [out] */ LPBSTR pbstrPackageFullName,
            /* [retval][out] */ LPBSTR pbstrAumidJson);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *Launch )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszAumid);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *Uninstall )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszPackageMoniker);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *GetInstalled )( 
            IXtfApplicationClient * This,
            /* [retval][out] */ LPBSTR pbstrAppList);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *GetDlc )( 
            IXtfApplicationClient * This,
            /* [retval][out] */ LPBSTR pbstrDlcList);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *QueryExecutionState )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszPackageMoniker,
            /* [retval][out] */ DWORD *dwState);
        
        HRESULT ( STDMETHODCALLTYPE *Suspend )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszPackageMoniker,
            /* [in] */ BOOL fAsDebugger);
        
        HRESULT ( STDMETHODCALLTYPE *Resume )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszPackageMoniker);
        
        HRESULT ( STDMETHODCALLTYPE *Terminate )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszPackageMoniker);
        
        HRESULT ( STDMETHODCALLTYPE *DebugEnable )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszPackageMoniker,
            /* [in] */ BOOL fEnable);
        
        HRESULT ( STDMETHODCALLTYPE *Constrain )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszPackageMoniker);
        
        HRESULT ( STDMETHODCALLTYPE *Unconstrain )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszPackageMoniker);
        
        HRESULT ( STDMETHODCALLTYPE *Snap )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszAumidOrCommand);
        
        HRESULT ( STDMETHODCALLTYPE *EnableGlobalOption )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszOption,
            /* [optional][in] */ LPCWSTR pszValue);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *SetDefaultApp )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszTitleId,
            /* [optional][in] */ LPCWSTR pszAumid);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *MarkAppAsProvisioned )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszPackageMoniker);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *DeployEx )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszDeployFilepath,
            /* [in] */ int deployTarget,
            /* [in] */ BOOL fRemoveExtraFiles,
            /* [in] */ IXtfDeployCallback *pCallback,
            /* [out] */ BOOL *pfCanceled,
            /* [out] */ int *pdwResult,
            /* [out] */ LPBSTR pbstrPackageFullName,
            /* [retval][out] */ LPBSTR pbstrAumidJson);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *DebugQuery )( 
            IXtfApplicationClient * This,
            /* [in] */ LPCWSTR pszPackageMoniker,
            /* [retval][out] */ BOOL *pfEnabled);
        
        END_INTERFACE
    } IXtfApplicationClientVtbl;

    interface IXtfApplicationClient
    {
        CONST_VTBL struct IXtfApplicationClientVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfApplicationClient_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfApplicationClient_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfApplicationClient_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfApplicationClient_Deploy(This,pszDeployFilepath,fRemoveExtraFiles,pCallback,pfCanceled,pdwResult,pbstrPackageFullName,pbstrAumidJson)	\
    ( (This)->lpVtbl -> Deploy(This,pszDeployFilepath,fRemoveExtraFiles,pCallback,pfCanceled,pdwResult,pbstrPackageFullName,pbstrAumidJson) ) 

#define IXtfApplicationClient_DeployToTitleScratch(This,pszDeployFilepath,pszTitleScratchRelativePath,fRemoveExtraFiles,pCallback,pfCanceled,pdwResult,pbstrPackageFullName,pbstrAumidJson)	\
    ( (This)->lpVtbl -> DeployToTitleScratch(This,pszDeployFilepath,pszTitleScratchRelativePath,fRemoveExtraFiles,pCallback,pfCanceled,pdwResult,pbstrPackageFullName,pbstrAumidJson) ) 

#define IXtfApplicationClient_Launch(This,pszAumid)	\
    ( (This)->lpVtbl -> Launch(This,pszAumid) ) 

#define IXtfApplicationClient_Uninstall(This,pszPackageMoniker)	\
    ( (This)->lpVtbl -> Uninstall(This,pszPackageMoniker) ) 

#define IXtfApplicationClient_GetInstalled(This,pbstrAppList)	\
    ( (This)->lpVtbl -> GetInstalled(This,pbstrAppList) ) 

#define IXtfApplicationClient_GetDlc(This,pbstrDlcList)	\
    ( (This)->lpVtbl -> GetDlc(This,pbstrDlcList) ) 

#define IXtfApplicationClient_QueryExecutionState(This,pszPackageMoniker,dwState)	\
    ( (This)->lpVtbl -> QueryExecutionState(This,pszPackageMoniker,dwState) ) 

#define IXtfApplicationClient_Suspend(This,pszPackageMoniker,fAsDebugger)	\
    ( (This)->lpVtbl -> Suspend(This,pszPackageMoniker,fAsDebugger) ) 

#define IXtfApplicationClient_Resume(This,pszPackageMoniker)	\
    ( (This)->lpVtbl -> Resume(This,pszPackageMoniker) ) 

#define IXtfApplicationClient_Terminate(This,pszPackageMoniker)	\
    ( (This)->lpVtbl -> Terminate(This,pszPackageMoniker) ) 

#define IXtfApplicationClient_DebugEnable(This,pszPackageMoniker,fEnable)	\
    ( (This)->lpVtbl -> DebugEnable(This,pszPackageMoniker,fEnable) ) 

#define IXtfApplicationClient_Constrain(This,pszPackageMoniker)	\
    ( (This)->lpVtbl -> Constrain(This,pszPackageMoniker) ) 

#define IXtfApplicationClient_Unconstrain(This,pszPackageMoniker)	\
    ( (This)->lpVtbl -> Unconstrain(This,pszPackageMoniker) ) 

#define IXtfApplicationClient_Snap(This,pszAumidOrCommand)	\
    ( (This)->lpVtbl -> Snap(This,pszAumidOrCommand) ) 

#define IXtfApplicationClient_EnableGlobalOption(This,pszOption,pszValue)	\
    ( (This)->lpVtbl -> EnableGlobalOption(This,pszOption,pszValue) ) 

#define IXtfApplicationClient_SetDefaultApp(This,pszTitleId,pszAumid)	\
    ( (This)->lpVtbl -> SetDefaultApp(This,pszTitleId,pszAumid) ) 

#define IXtfApplicationClient_MarkAppAsProvisioned(This,pszPackageMoniker)	\
    ( (This)->lpVtbl -> MarkAppAsProvisioned(This,pszPackageMoniker) ) 

#define IXtfApplicationClient_DeployEx(This,pszDeployFilepath,deployTarget,fRemoveExtraFiles,pCallback,pfCanceled,pdwResult,pbstrPackageFullName,pbstrAumidJson)	\
    ( (This)->lpVtbl -> DeployEx(This,pszDeployFilepath,deployTarget,fRemoveExtraFiles,pCallback,pfCanceled,pdwResult,pbstrPackageFullName,pbstrAumidJson) ) 

#define IXtfApplicationClient_DebugQuery(This,pszPackageMoniker,pfEnabled)	\
    ( (This)->lpVtbl -> DebugQuery(This,pszPackageMoniker,pfEnabled) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfApplicationClient_INTERFACE_DEFINED__ */



#ifndef __XtfApplication_LIBRARY_DEFINED__
#define __XtfApplication_LIBRARY_DEFINED__

/* library XtfApplication */
/* [version][uuid] */ 


EXTERN_C const IID LIBID_XtfApplication;

EXTERN_C const CLSID CLSID_XtfApplication;

#ifdef __cplusplus

class DECLSPEC_UUID("25d45eb5-6131-4164-917b-257e28f656dd")
XtfApplication;
#endif
#endif /* __XtfApplication_LIBRARY_DEFINED__ */

/* interface __MIDL_itf_xtfapplication_0000_0003 */
/* [local] */ 

HRESULT __stdcall XtfCreateApplicationClient( 
    /* [in] */ LPCWSTR pszAddress,
    /* [in] */ REFIID riid,
    /* [iid_is][out] */ void **ppvObject);



extern RPC_IF_HANDLE __MIDL_itf_xtfapplication_0000_0003_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfapplication_0000_0003_v0_0_s_ifspec;

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif


