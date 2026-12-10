/* ==============================================================================
 * Copyright (c) Microsoft Corporation.  All rights reserved.
 * =========================================================================== */
#pragma once

#ifndef _GXDK_
#define _GXDK_

#ifdef _GXDK_VER
#undef _GXDK_VER
#endif

/* Version */
#define _GXDK_VER                0x65F425BD

#if !defined (_GXDK_NO_XBLD_INFO)

#define _GXDK_STRINGIZE(s)       #s
#define _GXDK_STRINGIZE_W(s)     L## #s
#define GXDK_STRINGIZE(s)        _GXDK_STRINGIZE(s)
#define GXDK_STRINGIZE_W(s)      _GXDK_STRINGIZE_W(s)

/*  Edition  */
#define _GXDK_YY                 26
#define _GXDK_MM_NUM             10
#define _GXDK_MM                 10
#define _GXDK_QFE_NUM            0            /* QFE version used in comparisons */
#define _GXDK_QFE                00        /* This goes into the 6 digit edition */
#define _GXDK_FULLYY             2026
#define _GXDK_EDITION            261000


#if (_GXDK_YY > 0)
    #if    (_GXDK_YY > 99)
        #pragma error "Invalid _GXDK_YY value, must be in the range 01-99"
    #endif
#else
    #pragma error "Invalid _GXDK_YY value, must be in the range 01-99"
#endif

#if    (_GXDK_QFE_NUM > 0)
    #define _GXDK_QFE_NAME_VALID
    #define _GXDK_QFE_NAME       "Update " GXDK_STRINGIZE(_GXDK_QFE_NUM)
    #define _GXDK_QFE_NAME_W    L"Update " GXDK_STRINGIZE_W(_GXDK_QFE_NUM)
#elif  (_GXDK_QFE_NUM == 0)
    #define _GXDK_QFE_NAME       ""
    #define _GXDK_QFE_NAME_W    L""
#else
    #pragma error "Invalid _GXDK_QFE value, must be in the range 0+"
#endif

#if    (_GXDK_MM_NUM == 12)
    #define _GXDK_MM_NAME        "December"
    #define _GXDK_MM_NAME_W     L"December"
#elif  (_GXDK_MM_NUM == 11)
    #define _GXDK_MM_NAME        "November"
    #define _GXDK_MM_NAME_W     L"November"
#elif  (_GXDK_MM_NUM == 10)
    #define _GXDK_MM_NAME        "October"
    #define _GXDK_MM_NAME_W     L"October"
#elif  (_GXDK_MM_NUM == 9)
    #define _GXDK_MM_NAME        "September"
    #define _GXDK_MM_NAME_W     L"September"
#elif  (_GXDK_MM_NUM == 8)
    #define _GXDK_MM_NAME        "August"
    #define _GXDK_MM_NAME_W     L"August"
#elif  (_GXDK_MM_NUM == 7)
    #define _GXDK_MM_NAME        "July"
    #define _GXDK_MM_NAME_W     L"July"
#elif  (_GXDK_MM_NUM == 6)
    #define _GXDK_MM_NAME        "June"
    #define _GXDK_MM_NAME_W     L"June"
#elif  (_GXDK_MM_NUM == 5)
    #define _GXDK_MM_NAME        "May"
    #define _GXDK_MM_NAME_W     L"May"
#elif  (_GXDK_MM_NUM == 4)
    #define _GXDK_MM_NAME        "April"
    #define _GXDK_MM_NAME_W     L"April"
#elif  (_GXDK_MM_NUM == 3)
    #define _GXDK_MM_NAME        "March"
    #define _GXDK_MM_NAME_W     L"March"
#elif  (_GXDK_MM_NUM == 2)
    #define _GXDK_MM_NAME        "February"
    #define _GXDK_MM_NAME_W     L"February"
#elif  (_GXDK_MM_NUM == 1)
    #define _GXDK_MM_NAME        "January"
    #define _GXDK_MM_NAME_W     L"January"
#else
    #pragma error "Invalid _GXDK_MM value, must be in the range 01-12"
#endif

#ifdef _GXDK_VER_STRING
#undef _GXDK_VER_STRING
#endif

#if defined(_GXDK_QFE_NAME_VALID)
    #define _GXDK_VER_STRING   _GXDK_MM_NAME    " " GXDK_STRINGIZE(_GXDK_FULLYY)    " GXDK " _GXDK_QFE_NAME
    #define _GXDK_VER_STRING_W _GXDK_MM_NAME_W L" " GXDK_STRINGIZE_W(_GXDK_FULLYY) L" GXDK " _GXDK_QFE_NAME_W
    #define _GXDK_VER_STRING_COMPACT_W _GXDK_MM_NAME_W L" " GXDK_STRINGIZE_W(_GXDK_FULLYY) L" " _GXDK_QFE_NAME_W
#else
    #define _GXDK_VER_STRING   _GXDK_MM_NAME    " " GXDK_STRINGIZE(_GXDK_FULLYY)    " GXDK"
    #define _GXDK_VER_STRING_W _GXDK_MM_NAME_W L" " GXDK_STRINGIZE_W(_GXDK_FULLYY) L" GXDK"
    #define _GXDK_VER_STRING_COMPACT_W _GXDK_MM_NAME_W L" " GXDK_STRINGIZE_W(_GXDK_FULLYY)
#endif


/* Release / debug / profile */
#if defined (PROFILE)
    #define _GXDK_CLIENTBLDMODE     "profile"
    #define _GXDK_CLIENTBLDMODE_W  L"profile"
#endif


#define _GXDKVER_PRODUCTMAJORVERSION     10
#define _GXDKVER_PRODUCTMINORVERSION     0
#define _GXDKVER_PRODUCTBUILD_QFE        9661
#define _GXDKVER_PRODUCTBUILDVER_FULL    10.0.26100.9661

/* Compiler */
#ifdef __clang__
#define _GXDK_FULLMSCVVER_               "clang." __clang_version__
#define _GXDK_FULLMSCVVER_W_             L"clang." __clang_version__
#elif defined(_MSC_FULL_VER)
#define _GXDK_FULLMSCVVER_               GXDK_STRINGIZE(_MSC_FULL_VER)    "." GXDK_STRINGIZE(_MSC_BUILD)
#define _GXDK_FULLMSCVVER_W_             GXDK_STRINGIZE_W(_MSC_FULL_VER) L"." GXDK_STRINGIZE_W(_MSC_BUILD)
#else
#define _GXDK_FULLMSCVVER_               "UnknownCompiler"
#define _GXDK_FULLMSCVVER_W_             L"UnknownCompiler"
#endif

/* .xbld linker section */
#ifdef __cplusplus
extern "C" {
#endif

#pragma section(".xbld", read, write, discard)

#ifdef _M_IX86
#define underscore(s) s
#else
#define underscore(s) _##s
#endif

/* Leaving this variable for backwards compatibility but only need the edition-specific one preserved by the linker */
    __declspec(allocate(".xbld")) __declspec(selectany) char underscore(XBLD_GXDK_NAME)[] = "_xbld_name=" _GXDK_VER_STRING;
#pragma comment(linker, "/include:_XBLD_GXDK_NAME_261000")
    __declspec(allocate(".xbld")) __declspec(selectany) char underscore(XBLD_GXDK_NAME_261000)[] = "_xbld_edition_name=GXDK," _GXDK_VER_STRING;
/* Leaving this variable for backwards compatibility but only need the edition-specific one preserved by the linker */
    __declspec(allocate(".xbld")) __declspec(selectany) char underscore(XBLD_GXDK_PRODUCTBUILDVER_FULL)[] = "_xbld_full_productbuild=" GXDK_STRINGIZE(_GXDKVER_PRODUCTBUILDVER_FULL);
#pragma comment(linker, "/include:_XBLD_GXDK_PRODUCTBUILDVER_FULL_261000")
    __declspec(allocate(".xbld")) __declspec(selectany) char underscore(XBLD_GXDK_PRODUCTBUILDVER_FULL_261000)[] = "_xbld_edition_full_productbuild=GXDK," GXDK_STRINGIZE(_GXDKVER_PRODUCTBUILDVER_FULL);
/* Leaving this variable for backwards compatibility but only need the edition-specific one preserved by the linker */
    __declspec(allocate(".xbld")) __declspec(selectany) char underscore(XBLD_GXDK_EDITION)[] = "_xbld_edition=" GXDK_STRINGIZE(_GXDK_EDITION);
#pragma comment(linker, "/include:_XBLD_GXDK_EDITION_261000")
    __declspec(allocate(".xbld")) __declspec(selectany) char underscore(XBLD_GXDK_EDITION_261000)[] = "_xbld_edition_sdktype=GXDK," GXDK_STRINGIZE(_GXDK_EDITION);
/* Leaving this variable for backwards compatibility but only need the edition-specific one preserved by the linker */
 __declspec(allocate(".xbld")) __declspec(selectany) char underscore(XBLD_GXDK_MSCVER)[]    = "_xbld_mscver=" _GXDK_FULLMSCVVER_;
#pragma comment(linker, "/include:_XBLD_GXDK_MSCVER_261000")
    __declspec(allocate(".xbld")) __declspec(selectany) char underscore(XBLD_GXDK_MSCVER_261000)[]    = "_xbld_edition_mscver=GXDK," _GXDK_FULLMSCVVER_;
/* Leaving this variable for backwards compatibility but only need the edition-specific one preserved by the linker */
__declspec(allocate(".xbld")) __declspec(selectany) char underscore(XBLD_GXDK_BUILD)[] = "_xbld_build=" GXDK_STRINGIZE(_GXDK_VER);
#pragma comment(linker, "/include:_XBLD_GXDK_BUILD_261000")
    __declspec(allocate(".xbld")) __declspec(selectany) char underscore(XBLD_GXDK_BUILD_261000)[] = "_xbld_edition_build=GXDK," GXDK_STRINGIZE(_GXDK_VER);


#if defined (_GXDK_CLIENTBLDMODE)
/* Leaving this variable for backwards compatibility but only need the edition-specific one preserved by the linker */
   __declspec(allocate(".xbld")) __declspec(selectany) char underscore(XBLD_GXDK_CLIENT_BUILD_TYPE)[] = "_xbld_clientbldtype=" _GXDK_CLIENTBLDMODE;
#pragma comment(linker, "/include:_XBLD_GXDK_CLIENT_BUILD_TYPE_261000")
    __declspec(allocate(".xbld")) __declspec(selectany) char underscore(XBLD_GXDK_CLIENT_BUILD_TYPE_261000)[] = "_xbld_edition_clientbldtype=GXDK," _GXDK_CLIENTBLDMODE;
#endif

#pragma data_seg()

#ifdef __cplusplus
}
#endif


#endif /* _GXDK_NO_XBLD_INFO */
#endif /* _GXDK_ */
