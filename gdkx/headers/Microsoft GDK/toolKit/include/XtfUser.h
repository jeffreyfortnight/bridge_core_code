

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

#ifndef __xtfuser_h__
#define __xtfuser_h__

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

/* Forward Declarations */ 

#ifndef __IXtfUserClient_FWD_DEFINED__
#define __IXtfUserClient_FWD_DEFINED__
typedef interface IXtfUserClient IXtfUserClient;

#endif 	/* __IXtfUserClient_FWD_DEFINED__ */


#ifndef __XtfUserClient_FWD_DEFINED__
#define __XtfUserClient_FWD_DEFINED__

#ifdef __cplusplus
typedef class XtfUserClient XtfUserClient;
#else
typedef struct XtfUserClient XtfUserClient;
#endif /* __cplusplus */

#endif 	/* __XtfUserClient_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"

#ifdef __cplusplus
extern "C"{
#endif 


/* interface __MIDL_itf_xtfuser_0000_0000 */
/* [local] */ 

#define	EMAIL_MAX_LENGTH	( 256 )

#define	GAMERTAG_MAX_LENGTH	( 32 )

#define	XUID_MAX_LENGTH	( 21 )

typedef struct XTF_USER_XUID
    {
    WCHAR szXuid[ 21 ];
    } 	XTF_USER_XUID;

typedef struct XTF_USER_XUID *PXTF_USER_XUID;

typedef 
enum XTF_USER_AGE_GROUP
    {
        XTF_USER_AGE_GROUP_UNKNOWN	= 0,
        XTF_USER_AGE_GROUP_ADULT	= ( XTF_USER_AGE_GROUP_UNKNOWN + 1 ) ,
        XTF_USER_AGE_GROUP_TEEN	= ( XTF_USER_AGE_GROUP_ADULT + 1 ) ,
        XTF_USER_AGE_GROUP_CHILD	= ( XTF_USER_AGE_GROUP_TEEN + 1 ) 
    } 	XTF_USER_AGE_GROUP;

typedef struct XTF_USER_DATA
    {
    UINT32 userId;
    WCHAR szEmailAddress[ 256 ];
    WCHAR szGamertag[ 32 ];
    BOOL bSignedIn;
    XTF_USER_XUID xuid;
    BOOL bAutoSignIn;
    } 	XTF_USER_DATA;

typedef struct XTF_USER_DATA *PXTF_USER_DATA;

typedef struct XTF_USER_DATA_V2
    {
    XTF_USER_DATA userData;
    XTF_USER_AGE_GROUP userAgeGroup;
    } 	XTF_USER_DATA_V2;



extern RPC_IF_HANDLE __MIDL_itf_xtfuser_0000_0000_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfuser_0000_0000_v0_0_s_ifspec;

#ifndef __IXtfUserClient_INTERFACE_DEFINED__
#define __IXtfUserClient_INTERFACE_DEFINED__

/* interface IXtfUserClient */
/* [uuid][local][object] */ 


EXTERN_C const IID IID_IXtfUserClient;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("A8F39957-46CD-4A93-B6C1-5BE3DA00F7E7")
    IXtfUserClient : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE AddSponsoredUser( 
            /* [out] */ UINT32 *pUserId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE AddUser( 
            /* [in] */ LPCWSTR emailAddress,
            /* [out] */ UINT32 *pUserId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE DeleteAllUsers( void) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE DeleteUserId( 
            /* [in] */ UINT32 userId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE DeleteUser( 
            /* [in] */ LPCWSTR userName) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE ListUsers( 
            /* [out] */ XTF_USER_DATA **ppUserData,
            /* [out] */ UINT32 *pCount) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE PairControllerWithUserId( 
            /* [in] */ UINT32 userId,
            /* [in] */ UINT64 controllerId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE PairControllerWithUser( 
            /* [in] */ LPCWSTR userName,
            /* [in] */ UINT64 controllerId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SigninUserId( 
            /* [in] */ UINT32 userId,
            /* [in] */ LPCWSTR password,
            /* [in] */ BOOL bStorePassword) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SigninUser( 
            /* [in] */ LPCWSTR emailAddress,
            /* [in] */ LPCWSTR password,
            /* [in] */ BOOL bStorePassword,
            /* [out] */ UINT32 *pUserId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SignoutUserId( 
            /* [in] */ UINT32 userId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SignoutUser( 
            /* [in] */ LPCWSTR userName) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE AddLocalUsersToParty( 
            /* [in] */ UINT32 titleId,
            /* [in] */ XTF_USER_XUID actingUserXuid,
            /* [in] */ XTF_USER_XUID *localUserXuids,
            /* [in] */ UINT32 countLocalUserXuids) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE RemoveLocalUsersFromParty( 
            /* [in] */ UINT32 titleId,
            /* [in] */ XTF_USER_XUID *localUserXuids,
            /* [in] */ UINT32 countLocalUserXuids) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetPartyId( 
            /* [in] */ UINT32 titleId,
            /* [out] */ LPBSTR pbstrPartyId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE InviteToParty( 
            /* [in] */ UINT32 titleId,
            /* [in] */ XTF_USER_XUID actingUserXuid,
            /* [in] */ XTF_USER_XUID *pXuidsToInvite,
            /* [in] */ UINT32 countXuidsToInvite) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE AcceptInviteToParty( 
            /* [in] */ XTF_USER_XUID actingUserXuid,
            /* [in] */ LPCWSTR partyId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE DeclineInviteToParty( 
            /* [in] */ XTF_USER_XUID actingUserXuid,
            /* [in] */ LPCWSTR partyId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetPartyMembers( 
            /* [in] */ UINT32 titleId,
            /* [out] */ XTF_USER_XUID **ppMembers,
            /* [out] */ UINT32 *pCountMembers,
            /* [out] */ XTF_USER_XUID **ppReservedMembers,
            /* [out] */ UINT32 *pCountReservedMembers) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE PairControllerWithUserIdExclusive( 
            /* [in] */ UINT32 userId,
            /* [in] */ UINT64 controllerId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE PairControllerWithUserExclusive( 
            /* [in] */ LPCWSTR userName,
            /* [in] */ UINT64 controllerId) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE ListUsersEx( 
            /* [out] */ XTF_USER_DATA_V2 **ppUserData,
            /* [out] */ UINT32 *pCount) = 0;
        
    };
    
    
#else 	/* C style interface */

    typedef struct IXtfUserClientVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IXtfUserClient * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IXtfUserClient * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IXtfUserClient * This);
        
        HRESULT ( STDMETHODCALLTYPE *AddSponsoredUser )( 
            IXtfUserClient * This,
            /* [out] */ UINT32 *pUserId);
        
        HRESULT ( STDMETHODCALLTYPE *AddUser )( 
            IXtfUserClient * This,
            /* [in] */ LPCWSTR emailAddress,
            /* [out] */ UINT32 *pUserId);
        
        HRESULT ( STDMETHODCALLTYPE *DeleteAllUsers )( 
            IXtfUserClient * This);
        
        HRESULT ( STDMETHODCALLTYPE *DeleteUserId )( 
            IXtfUserClient * This,
            /* [in] */ UINT32 userId);
        
        HRESULT ( STDMETHODCALLTYPE *DeleteUser )( 
            IXtfUserClient * This,
            /* [in] */ LPCWSTR userName);
        
        HRESULT ( STDMETHODCALLTYPE *ListUsers )( 
            IXtfUserClient * This,
            /* [out] */ XTF_USER_DATA **ppUserData,
            /* [out] */ UINT32 *pCount);
        
        HRESULT ( STDMETHODCALLTYPE *PairControllerWithUserId )( 
            IXtfUserClient * This,
            /* [in] */ UINT32 userId,
            /* [in] */ UINT64 controllerId);
        
        HRESULT ( STDMETHODCALLTYPE *PairControllerWithUser )( 
            IXtfUserClient * This,
            /* [in] */ LPCWSTR userName,
            /* [in] */ UINT64 controllerId);
        
        HRESULT ( STDMETHODCALLTYPE *SigninUserId )( 
            IXtfUserClient * This,
            /* [in] */ UINT32 userId,
            /* [in] */ LPCWSTR password,
            /* [in] */ BOOL bStorePassword);
        
        HRESULT ( STDMETHODCALLTYPE *SigninUser )( 
            IXtfUserClient * This,
            /* [in] */ LPCWSTR emailAddress,
            /* [in] */ LPCWSTR password,
            /* [in] */ BOOL bStorePassword,
            /* [out] */ UINT32 *pUserId);
        
        HRESULT ( STDMETHODCALLTYPE *SignoutUserId )( 
            IXtfUserClient * This,
            /* [in] */ UINT32 userId);
        
        HRESULT ( STDMETHODCALLTYPE *SignoutUser )( 
            IXtfUserClient * This,
            /* [in] */ LPCWSTR userName);
        
        HRESULT ( STDMETHODCALLTYPE *AddLocalUsersToParty )( 
            IXtfUserClient * This,
            /* [in] */ UINT32 titleId,
            /* [in] */ XTF_USER_XUID actingUserXuid,
            /* [in] */ XTF_USER_XUID *localUserXuids,
            /* [in] */ UINT32 countLocalUserXuids);
        
        HRESULT ( STDMETHODCALLTYPE *RemoveLocalUsersFromParty )( 
            IXtfUserClient * This,
            /* [in] */ UINT32 titleId,
            /* [in] */ XTF_USER_XUID *localUserXuids,
            /* [in] */ UINT32 countLocalUserXuids);
        
        HRESULT ( STDMETHODCALLTYPE *GetPartyId )( 
            IXtfUserClient * This,
            /* [in] */ UINT32 titleId,
            /* [out] */ LPBSTR pbstrPartyId);
        
        HRESULT ( STDMETHODCALLTYPE *InviteToParty )( 
            IXtfUserClient * This,
            /* [in] */ UINT32 titleId,
            /* [in] */ XTF_USER_XUID actingUserXuid,
            /* [in] */ XTF_USER_XUID *pXuidsToInvite,
            /* [in] */ UINT32 countXuidsToInvite);
        
        HRESULT ( STDMETHODCALLTYPE *AcceptInviteToParty )( 
            IXtfUserClient * This,
            /* [in] */ XTF_USER_XUID actingUserXuid,
            /* [in] */ LPCWSTR partyId);
        
        HRESULT ( STDMETHODCALLTYPE *DeclineInviteToParty )( 
            IXtfUserClient * This,
            /* [in] */ XTF_USER_XUID actingUserXuid,
            /* [in] */ LPCWSTR partyId);
        
        HRESULT ( STDMETHODCALLTYPE *GetPartyMembers )( 
            IXtfUserClient * This,
            /* [in] */ UINT32 titleId,
            /* [out] */ XTF_USER_XUID **ppMembers,
            /* [out] */ UINT32 *pCountMembers,
            /* [out] */ XTF_USER_XUID **ppReservedMembers,
            /* [out] */ UINT32 *pCountReservedMembers);
        
        HRESULT ( STDMETHODCALLTYPE *PairControllerWithUserIdExclusive )( 
            IXtfUserClient * This,
            /* [in] */ UINT32 userId,
            /* [in] */ UINT64 controllerId);
        
        HRESULT ( STDMETHODCALLTYPE *PairControllerWithUserExclusive )( 
            IXtfUserClient * This,
            /* [in] */ LPCWSTR userName,
            /* [in] */ UINT64 controllerId);
        
        HRESULT ( STDMETHODCALLTYPE *ListUsersEx )( 
            IXtfUserClient * This,
            /* [out] */ XTF_USER_DATA_V2 **ppUserData,
            /* [out] */ UINT32 *pCount);
        
        END_INTERFACE
    } IXtfUserClientVtbl;

    interface IXtfUserClient
    {
        CONST_VTBL struct IXtfUserClientVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IXtfUserClient_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IXtfUserClient_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IXtfUserClient_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IXtfUserClient_AddSponsoredUser(This,pUserId)	\
    ( (This)->lpVtbl -> AddSponsoredUser(This,pUserId) ) 

#define IXtfUserClient_AddUser(This,emailAddress,pUserId)	\
    ( (This)->lpVtbl -> AddUser(This,emailAddress,pUserId) ) 

#define IXtfUserClient_DeleteAllUsers(This)	\
    ( (This)->lpVtbl -> DeleteAllUsers(This) ) 

#define IXtfUserClient_DeleteUserId(This,userId)	\
    ( (This)->lpVtbl -> DeleteUserId(This,userId) ) 

#define IXtfUserClient_DeleteUser(This,userName)	\
    ( (This)->lpVtbl -> DeleteUser(This,userName) ) 

#define IXtfUserClient_ListUsers(This,ppUserData,pCount)	\
    ( (This)->lpVtbl -> ListUsers(This,ppUserData,pCount) ) 

#define IXtfUserClient_PairControllerWithUserId(This,userId,controllerId)	\
    ( (This)->lpVtbl -> PairControllerWithUserId(This,userId,controllerId) ) 

#define IXtfUserClient_PairControllerWithUser(This,userName,controllerId)	\
    ( (This)->lpVtbl -> PairControllerWithUser(This,userName,controllerId) ) 

#define IXtfUserClient_SigninUserId(This,userId,password,bStorePassword)	\
    ( (This)->lpVtbl -> SigninUserId(This,userId,password,bStorePassword) ) 

#define IXtfUserClient_SigninUser(This,emailAddress,password,bStorePassword,pUserId)	\
    ( (This)->lpVtbl -> SigninUser(This,emailAddress,password,bStorePassword,pUserId) ) 

#define IXtfUserClient_SignoutUserId(This,userId)	\
    ( (This)->lpVtbl -> SignoutUserId(This,userId) ) 

#define IXtfUserClient_SignoutUser(This,userName)	\
    ( (This)->lpVtbl -> SignoutUser(This,userName) ) 

#define IXtfUserClient_AddLocalUsersToParty(This,titleId,actingUserXuid,localUserXuids,countLocalUserXuids)	\
    ( (This)->lpVtbl -> AddLocalUsersToParty(This,titleId,actingUserXuid,localUserXuids,countLocalUserXuids) ) 

#define IXtfUserClient_RemoveLocalUsersFromParty(This,titleId,localUserXuids,countLocalUserXuids)	\
    ( (This)->lpVtbl -> RemoveLocalUsersFromParty(This,titleId,localUserXuids,countLocalUserXuids) ) 

#define IXtfUserClient_GetPartyId(This,titleId,pbstrPartyId)	\
    ( (This)->lpVtbl -> GetPartyId(This,titleId,pbstrPartyId) ) 

#define IXtfUserClient_InviteToParty(This,titleId,actingUserXuid,pXuidsToInvite,countXuidsToInvite)	\
    ( (This)->lpVtbl -> InviteToParty(This,titleId,actingUserXuid,pXuidsToInvite,countXuidsToInvite) ) 

#define IXtfUserClient_AcceptInviteToParty(This,actingUserXuid,partyId)	\
    ( (This)->lpVtbl -> AcceptInviteToParty(This,actingUserXuid,partyId) ) 

#define IXtfUserClient_DeclineInviteToParty(This,actingUserXuid,partyId)	\
    ( (This)->lpVtbl -> DeclineInviteToParty(This,actingUserXuid,partyId) ) 

#define IXtfUserClient_GetPartyMembers(This,titleId,ppMembers,pCountMembers,ppReservedMembers,pCountReservedMembers)	\
    ( (This)->lpVtbl -> GetPartyMembers(This,titleId,ppMembers,pCountMembers,ppReservedMembers,pCountReservedMembers) ) 

#define IXtfUserClient_PairControllerWithUserIdExclusive(This,userId,controllerId)	\
    ( (This)->lpVtbl -> PairControllerWithUserIdExclusive(This,userId,controllerId) ) 

#define IXtfUserClient_PairControllerWithUserExclusive(This,userName,controllerId)	\
    ( (This)->lpVtbl -> PairControllerWithUserExclusive(This,userName,controllerId) ) 

#define IXtfUserClient_ListUsersEx(This,ppUserData,pCount)	\
    ( (This)->lpVtbl -> ListUsersEx(This,ppUserData,pCount) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */




#endif 	/* __IXtfUserClient_INTERFACE_DEFINED__ */



#ifndef __XtfUser_LIBRARY_DEFINED__
#define __XtfUser_LIBRARY_DEFINED__

/* library XtfUser */
/* [version][uuid] */ 


EXTERN_C const IID LIBID_XtfUser;

EXTERN_C const CLSID CLSID_XtfUserClient;

#ifdef __cplusplus

class DECLSPEC_UUID("637D7F5C-AC4C-4A19-8565-10592235D370")
XtfUserClient;
#endif
#endif /* __XtfUser_LIBRARY_DEFINED__ */

/* interface __MIDL_itf_xtfuser_0000_0002 */
/* [local] */ 

HRESULT __stdcall XtfCreateUserClient( 
    /* [in] */ LPCWSTR pszAddress,
    /* [in] */ REFIID riid,
    /* [iid_is][out] */ void **ppvObject);


#pragma pack()


extern RPC_IF_HANDLE __MIDL_itf_xtfuser_0000_0002_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_xtfuser_0000_0002_v0_0_s_ifspec;

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif


