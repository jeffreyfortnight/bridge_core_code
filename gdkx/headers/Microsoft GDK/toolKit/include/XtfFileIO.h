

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

#ifndef __xtffileio_h__
#define __xtffileio_h__

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

/* Forward Declarations */ 

#ifndef __IXtfFindFileCallback_FWD_DEFINED__
#define __IXtfFindFileCallback_FWD_DEFINED__
typedef interface IXtfFindFileCallback IXtfFindFileCallback;

#endif 	/* __IXtfFindFileCallback_FWD_DEFINED__ */


#ifndef __IXtfCopyFileCallback_FWD_DEFINED__
#define __IXtfCopyFileCallback_FWD_DEFINED__
typedef interface IXtfCopyFileCallback IXtfCopyFileCallback;

#endif 	/* __IXtfCopyFileCallback_FWD_DEFINED__ */


#ifndef __IXtfFileIOClient_FWD_DEFINED__
#define __IXtfFileIOClient_FWD_DEFINED__
typedef interface IXtfFileIOClient IXtfFileIOClient;

#endif 	/* __IXtfFileIOClient_FWD_DEFINED__ */


#ifndef __IXtfBatchFileIOClient_FWD_DEFINED__
#define __IXtfBatchFileIOClient_FWD_DEFINED__
typedef interface IXtfBatchFileIOClient IXtfBatchFileIOClient;

#endif 	/* __IXtfBatchFileIOClient_FWD_DEFINED__ */


#ifndef __XtfFileIOClient_FWD_DEFINED__
#define __XtfFileIOClient_FWD_DEFINED__

#ifdef __cplusplus
typedef class XtfFileIOClient XtfFileIOClient;
#else
typedef struct XtfFileIOClient XtfFileIOClient;
#endif /* __cplusplus */

#endif 	/* __XtfFileIOClient_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"

#ifdef __cplusplus
extern "C"{
#endif 


/* interface __MIDL_itf_xtffileio_0000_0000 */
/* [local] */ 

typedef /* [helpstring] */ struct XTFFILEIORESERVED
    {
    DWORD Data[ 5 ];
    } 	XTFFILEIORESERVED;

typedef /* [helpstring] */ struct XTFFILEINFO
    {
    /* [helpstring] */ LPCWSTR pszFileName;
    /* [helpstring] */ DWORD dwFileAttributes;
    /* [helpstring] */ ULONGLONG ullCreationTime;
    /* [helpstring] */ ULONGLONG ullLastAccessTime;
    /* [helpstring] */ ULONGLONG ullLastWriteTime;
    /* [helpstring] */ ULONGLONG ullFileSize;
    /* [helpstring] */ XTFFILEIORESERVED Reserved;
    } 	XTFFILEINFO;

typedef /* [helpstring] */ struct XTFFILEINFO *LPXTFFILEINFO;

typedef const XTFFILEINFO *LPCXTFFILEINFO;

#define	XTFCOPYFILE_SHAREWRITE	( 0x40000000 )

#define	XTFCOPYFILE_DEFER	( 0x80000000 )

#define	XTFCOPYFILE_MASK	( ( XTFCOPYFILE_SHAREWRITE | XTFCOPYFILE_DEFER )  )

#define	XTFMOVEFILE_RENAME	( 0x1 )

#define	XTFMOVEFILE_DEFER	( 0x80000000 )

#define	XTFMOVEFILE_MASK	( ( XTFMOVEFILE_RENAME | XTFMOVEFILE_DEFER )  )

#define	XTFDELETEFILE_DEFER	( 0x80000000 )

#define	XTFDELETEFILE_MASK	( XTFDELETEFILE_DEFER )

#define	XTFREMOVEDIRECTORY_FORCE	( 0x1 )

#define	XTFREMOVEDIRECTORY_DEFER	( 0x80000000 )

#define	XTFREMOVEDIRECTORY_MASK	( ( XTFREMOVEDIRECTORY_FORCE | XTFREMOVEDIRECTORY_DEFER )  )



extern RPC_IF_HANDLE __MIDL_itf_xtffileio_0000_0000_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtffileio_0000_0000_v0_0_s_ifspec;

#ifndef __IXtfFindFileCallback_INTERFACE_DEFINED__
#define __IXtfFindFileCallback_INTERFACE_DEFINED__

/* interface IXtfFindFileCallback */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfFindFileCallback;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("216A4DDB-D306-42D7-A3B0-E0FA629F9E25")
    IXtfFindFileCallback : public IUnknown
    {
    public:
        virtual /* [helpstring] */ HRESULT STDMETHODCALLTYPE OnFoundFile( 
            /* [in] */ LPCWSTR pszRootDirectory,
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ LPCXTFFILEINFO pFileInfo) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfFindFileCallbackVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfFindFileCallback * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfFindFileCallback * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfFindFileCallback * This);
        
        /* [helpstring] */ HRESULT ( STDMETHODCALLTYPE *OnFoundFile )( 
            IXtfFindFileCallback * This,
            /* [in] */ LPCWSTR pszRootDirectory,
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ LPCXTFFILEINFO pFileInfo);
        
        END_INTERFACE
    } IXtfFindFileCallbackVtbl;

    interface IXtfFindFileCallback
    {
        CONST_VTBL struct IXtfFindFileCallbackVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfFindFileCallback_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfFindFileCallback_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfFindFileCallback_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfFindFileCallback_OnFoundFile(This,pszRootDirectory,pszSearchPattern,pFileInfo)	\
    ( (This)->lpVtbl -> OnFoundFile(This,pszRootDirectory,pszSearchPattern,pFileInfo) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfFindFileCallback_INTERFACE_DEFINED__ */


#ifndef __IXtfCopyFileCallback_INTERFACE_DEFINED__
#define __IXtfCopyFileCallback_INTERFACE_DEFINED__

/* interface IXtfCopyFileCallback */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfCopyFileCallback;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("9a5b91a6-4dc3-49e6-a5fb-fbda51442e47")
    IXtfCopyFileCallback : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE OnStartFileCopy( 
            /* [in] */ LPCWSTR pszRootDirectory,
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ LPCXTFFILEINFO pSrcFileInfo,
            /* [in] */ LPCWSTR pszDstFileName) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE OnFileCopyProgress( 
            /* [in] */ LPCWSTR pszSrcFileName,
            /* [in] */ LPCWSTR pszDstFileName,
            /* [in] */ ULONGLONG ullFileSize,
            /* [in] */ ULONGLONG ullBytesCopied) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE OnEndFileCopy( 
            /* [in] */ LPCWSTR pszRootDirectory,
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ LPCXTFFILEINFO pSrcFileInfo,
            /* [in] */ LPCWSTR pszDstFileName,
            /* [in] */ HRESULT hrErrorCode) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfCopyFileCallbackVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfCopyFileCallback * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfCopyFileCallback * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfCopyFileCallback * This);
        
        HRESULT ( STDMETHODCALLTYPE *OnStartFileCopy )( 
            IXtfCopyFileCallback * This,
            /* [in] */ LPCWSTR pszRootDirectory,
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ LPCXTFFILEINFO pSrcFileInfo,
            /* [in] */ LPCWSTR pszDstFileName);
        
        HRESULT ( STDMETHODCALLTYPE *OnFileCopyProgress )( 
            IXtfCopyFileCallback * This,
            /* [in] */ LPCWSTR pszSrcFileName,
            /* [in] */ LPCWSTR pszDstFileName,
            /* [in] */ ULONGLONG ullFileSize,
            /* [in] */ ULONGLONG ullBytesCopied);
        
        HRESULT ( STDMETHODCALLTYPE *OnEndFileCopy )( 
            IXtfCopyFileCallback * This,
            /* [in] */ LPCWSTR pszRootDirectory,
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ LPCXTFFILEINFO pSrcFileInfo,
            /* [in] */ LPCWSTR pszDstFileName,
            /* [in] */ HRESULT hrErrorCode);
        
        END_INTERFACE
    } IXtfCopyFileCallbackVtbl;

    interface IXtfCopyFileCallback
    {
        CONST_VTBL struct IXtfCopyFileCallbackVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfCopyFileCallback_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfCopyFileCallback_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfCopyFileCallback_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfCopyFileCallback_OnStartFileCopy(This,pszRootDirectory,pszSearchPattern,pSrcFileInfo,pszDstFileName)	\
    ( (This)->lpVtbl -> OnStartFileCopy(This,pszRootDirectory,pszSearchPattern,pSrcFileInfo,pszDstFileName) ) 

#define IXtfCopyFileCallback_OnFileCopyProgress(This,pszSrcFileName,pszDstFileName,ullFileSize,ullBytesCopied)	\
    ( (This)->lpVtbl -> OnFileCopyProgress(This,pszSrcFileName,pszDstFileName,ullFileSize,ullBytesCopied) ) 

#define IXtfCopyFileCallback_OnEndFileCopy(This,pszRootDirectory,pszSearchPattern,pSrcFileInfo,pszDstFileName,hrErrorCode)	\
    ( (This)->lpVtbl -> OnEndFileCopy(This,pszRootDirectory,pszSearchPattern,pSrcFileInfo,pszDstFileName,hrErrorCode) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfCopyFileCallback_INTERFACE_DEFINED__ */


#ifndef __IXtfFileIOClient_INTERFACE_DEFINED__
#define __IXtfFileIOClient_INTERFACE_DEFINED__

/* interface IXtfFileIOClient */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfFileIOClient;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("6B6B8463-A3FB-4BBF-95BE-0F6F1A40433C")
    IXtfFileIOClient : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE FindFiles( 
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ DWORD dwIncludeAttributes,
            /* [in] */ DWORD dwExcludeAttributes,
            /* [in] */ DWORD dwRecursionLevels,
            /* [in] */ DWORD dwFlags,
            /* [in] */ IXtfFindFileCallback *pCallback) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE CopyFiles( 
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ DWORD dwIncludeAttributes,
            /* [in] */ DWORD dwExcludeAttributes,
            /* [in] */ DWORD dwRecursionLevels,
            /* [in] */ LPCWSTR pszDstFileName,
            /* [in] */ DWORD dwFlags,
            /* [in] */ IXtfCopyFileCallback *pCallback) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE DeleteFiles( 
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ DWORD dwIncludeAttributes,
            /* [in] */ DWORD dwExcludeAttributes,
            /* [in] */ DWORD dwRecursionLevels,
            /* [in] */ DWORD dwFlags,
            /* [in] */ IXtfFindFileCallback *pCallback) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetFileSize( 
            /* [in] */ LPCWSTR pszFileName,
            /* [retval][out] */ PULONGLONG pullFileSize) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetFileAttributes( 
            /* [in] */ LPCWSTR pszFileName,
            /* [retval][out] */ LPDWORD pdwFileAttributes) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SetFileAttributes( 
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ DWORD dwIncludeAttributes,
            /* [in] */ DWORD dwExcludeAttributes,
            /* [in] */ DWORD dwRecursionLevels,
            /* [in] */ DWORD dwAddAttributes,
            /* [in] */ DWORD dwRemoveAttributes,
            /* [in] */ IXtfFindFileCallback *pCallback) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE CreateDirectory( 
            /* [in] */ LPCWSTR pszDirectory) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE RemoveDirectory( 
            /* [in] */ LPCWSTR pszDirectory,
            /* [in] */ DWORD dwFlags,
            /* [in] */ IXtfFindFileCallback *pCallback) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetFileInfo( 
            /* [in] */ LPCWSTR pszFileName,
            /* [out] */ LPXTFFILEINFO pFileInfo) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfFileIOClientVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfFileIOClient * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfFileIOClient * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfFileIOClient * This);
        
        HRESULT ( STDMETHODCALLTYPE *FindFiles )( 
            IXtfFileIOClient * This,
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ DWORD dwIncludeAttributes,
            /* [in] */ DWORD dwExcludeAttributes,
            /* [in] */ DWORD dwRecursionLevels,
            /* [in] */ DWORD dwFlags,
            /* [in] */ IXtfFindFileCallback *pCallback);
        
        HRESULT ( STDMETHODCALLTYPE *CopyFiles )( 
            IXtfFileIOClient * This,
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ DWORD dwIncludeAttributes,
            /* [in] */ DWORD dwExcludeAttributes,
            /* [in] */ DWORD dwRecursionLevels,
            /* [in] */ LPCWSTR pszDstFileName,
            /* [in] */ DWORD dwFlags,
            /* [in] */ IXtfCopyFileCallback *pCallback);
        
        HRESULT ( STDMETHODCALLTYPE *DeleteFiles )( 
            IXtfFileIOClient * This,
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ DWORD dwIncludeAttributes,
            /* [in] */ DWORD dwExcludeAttributes,
            /* [in] */ DWORD dwRecursionLevels,
            /* [in] */ DWORD dwFlags,
            /* [in] */ IXtfFindFileCallback *pCallback);
        
        HRESULT ( STDMETHODCALLTYPE *GetFileSize )( 
            IXtfFileIOClient * This,
            /* [in] */ LPCWSTR pszFileName,
            /* [retval][out] */ PULONGLONG pullFileSize);
        
        HRESULT ( STDMETHODCALLTYPE *GetFileAttributes )( 
            IXtfFileIOClient * This,
            /* [in] */ LPCWSTR pszFileName,
            /* [retval][out] */ LPDWORD pdwFileAttributes);
        
        HRESULT ( STDMETHODCALLTYPE *SetFileAttributes )( 
            IXtfFileIOClient * This,
            /* [in] */ LPCWSTR pszSearchPattern,
            /* [in] */ DWORD dwIncludeAttributes,
            /* [in] */ DWORD dwExcludeAttributes,
            /* [in] */ DWORD dwRecursionLevels,
            /* [in] */ DWORD dwAddAttributes,
            /* [in] */ DWORD dwRemoveAttributes,
            /* [in] */ IXtfFindFileCallback *pCallback);
        
        HRESULT ( STDMETHODCALLTYPE *CreateDirectory )( 
            IXtfFileIOClient * This,
            /* [in] */ LPCWSTR pszDirectory);
        
        HRESULT ( STDMETHODCALLTYPE *RemoveDirectory )( 
            IXtfFileIOClient * This,
            /* [in] */ LPCWSTR pszDirectory,
            /* [in] */ DWORD dwFlags,
            /* [in] */ IXtfFindFileCallback *pCallback);
        
        HRESULT ( STDMETHODCALLTYPE *GetFileInfo )( 
            IXtfFileIOClient * This,
            /* [in] */ LPCWSTR pszFileName,
            /* [out] */ LPXTFFILEINFO pFileInfo);
        
        END_INTERFACE
    } IXtfFileIOClientVtbl;

    interface IXtfFileIOClient
    {
        CONST_VTBL struct IXtfFileIOClientVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfFileIOClient_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfFileIOClient_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfFileIOClient_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfFileIOClient_FindFiles(This,pszSearchPattern,dwIncludeAttributes,dwExcludeAttributes,dwRecursionLevels,dwFlags,pCallback)	\
    ( (This)->lpVtbl -> FindFiles(This,pszSearchPattern,dwIncludeAttributes,dwExcludeAttributes,dwRecursionLevels,dwFlags,pCallback) ) 

#define IXtfFileIOClient_CopyFiles(This,pszSearchPattern,dwIncludeAttributes,dwExcludeAttributes,dwRecursionLevels,pszDstFileName,dwFlags,pCallback)	\
    ( (This)->lpVtbl -> CopyFiles(This,pszSearchPattern,dwIncludeAttributes,dwExcludeAttributes,dwRecursionLevels,pszDstFileName,dwFlags,pCallback) ) 

#define IXtfFileIOClient_DeleteFiles(This,pszSearchPattern,dwIncludeAttributes,dwExcludeAttributes,dwRecursionLevels,dwFlags,pCallback)	\
    ( (This)->lpVtbl -> DeleteFiles(This,pszSearchPattern,dwIncludeAttributes,dwExcludeAttributes,dwRecursionLevels,dwFlags,pCallback) ) 

#define IXtfFileIOClient_GetFileSize(This,pszFileName,pullFileSize)	\
    ( (This)->lpVtbl -> GetFileSize(This,pszFileName,pullFileSize) ) 

#define IXtfFileIOClient_GetFileAttributes(This,pszFileName,pdwFileAttributes)	\
    ( (This)->lpVtbl -> GetFileAttributes(This,pszFileName,pdwFileAttributes) ) 

#define IXtfFileIOClient_SetFileAttributes(This,pszSearchPattern,dwIncludeAttributes,dwExcludeAttributes,dwRecursionLevels,dwAddAttributes,dwRemoveAttributes,pCallback)	\
    ( (This)->lpVtbl -> SetFileAttributes(This,pszSearchPattern,dwIncludeAttributes,dwExcludeAttributes,dwRecursionLevels,dwAddAttributes,dwRemoveAttributes,pCallback) ) 

#define IXtfFileIOClient_CreateDirectory(This,pszDirectory)	\
    ( (This)->lpVtbl -> CreateDirectory(This,pszDirectory) ) 

#define IXtfFileIOClient_RemoveDirectory(This,pszDirectory,dwFlags,pCallback)	\
    ( (This)->lpVtbl -> RemoveDirectory(This,pszDirectory,dwFlags,pCallback) ) 

#define IXtfFileIOClient_GetFileInfo(This,pszFileName,pFileInfo)	\
    ( (This)->lpVtbl -> GetFileInfo(This,pszFileName,pFileInfo) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfFileIOClient_INTERFACE_DEFINED__ */


#ifndef __IXtfBatchFileIOClient_INTERFACE_DEFINED__
#define __IXtfBatchFileIOClient_INTERFACE_DEFINED__

/* interface IXtfBatchFileIOClient */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfBatchFileIOClient;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("b26df5eb-ee9c-401e-bc7a-ecb1dd23f76e")
    IXtfBatchFileIOClient : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE CopyFiles( 
            /* [in] */ LPCWSTR pszRootDirectory,
            /* [in] */ LPCWSTR *rgszRootDirectoryRelativeFiles,
            /* [in] */ DWORD cRootDirectoryRelativeFiles,
            /* [in] */ LPCWSTR pszDstDirectoryName,
            /* [in] */ DWORD dwFlags,
            /* [in] */ IXtfCopyFileCallback *pCallback) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfBatchFileIOClientVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfBatchFileIOClient * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfBatchFileIOClient * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfBatchFileIOClient * This);
        
        HRESULT ( STDMETHODCALLTYPE *CopyFiles )( 
            IXtfBatchFileIOClient * This,
            /* [in] */ LPCWSTR pszRootDirectory,
            /* [in] */ LPCWSTR *rgszRootDirectoryRelativeFiles,
            /* [in] */ DWORD cRootDirectoryRelativeFiles,
            /* [in] */ LPCWSTR pszDstDirectoryName,
            /* [in] */ DWORD dwFlags,
            /* [in] */ IXtfCopyFileCallback *pCallback);
        
        END_INTERFACE
    } IXtfBatchFileIOClientVtbl;

    interface IXtfBatchFileIOClient
    {
        CONST_VTBL struct IXtfBatchFileIOClientVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfBatchFileIOClient_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfBatchFileIOClient_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfBatchFileIOClient_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfBatchFileIOClient_CopyFiles(This,pszRootDirectory,rgszRootDirectoryRelativeFiles,cRootDirectoryRelativeFiles,pszDstDirectoryName,dwFlags,pCallback)	\
    ( (This)->lpVtbl -> CopyFiles(This,pszRootDirectory,rgszRootDirectoryRelativeFiles,cRootDirectoryRelativeFiles,pszDstDirectoryName,dwFlags,pCallback) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfBatchFileIOClient_INTERFACE_DEFINED__ */



#ifndef __XtfFileIO_LIBRARY_DEFINED__
#define __XtfFileIO_LIBRARY_DEFINED__

/* library XtfFileIO */
/* [version][uuid] */ 


EXTERN_C const IID LIBID_XtfFileIO;

EXTERN_C const CLSID CLSID_XtfFileIOClient;

#ifdef __cplusplus

class DECLSPEC_UUID("dfa7ed19-3832-468f-aff7-d96d00748787")
XtfFileIOClient;
#endif
#endif /* __XtfFileIO_LIBRARY_DEFINED__ */

/* interface __MIDL_itf_xtffileio_0000_0005 */
/* [local] */ 

HRESULT __stdcall XtfCreateFileIOClient( 
    /* [in] */ LPCWSTR pszAddress,
    /* [in] */ REFIID riid,
    /* [annotation][iid_is][out] */ 
    __deref_out  void **ppvObject);



extern RPC_IF_HANDLE __MIDL_itf_xtffileio_0000_0005_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtffileio_0000_0005_v0_0_s_ifspec;

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif


