// Crypto.cpp : implementation of CCrypto (Windows CryptoAPI 2.0, CALG_MD5).
//
#include "stdafx.h"
#include <wincrypt.h>
#include "Infrastructure/Crypto.h"
#include "MdmsConstants.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static const char g_szHexDigits[] = "0123456789abcdef";

CString CCrypto::Md5Hex(const CString& strData)
{
    HCRYPTPROV hProv = 0;
    HCRYPTHASH hHash = 0;
    BYTE abHash[16];
    DWORD dwLen = 16;
    CString strHex;
    int i;

    if (!CryptAcquireContext(&hProv, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT))
        return _T("");
    if (CryptCreateHash(hProv, CALG_MD5, 0, 0, &hHash))
    {
        if (CryptHashData(hHash, (const BYTE*)(LPCTSTR)strData, (DWORD)strData.GetLength(), 0) &&
            CryptGetHashParam(hHash, HP_HASHVAL, abHash, &dwLen, 0))
        {
            for (i = 0; i < 16; i++)
            {
                strHex += (TCHAR)g_szHexDigits[(abHash[i] >> 4) & 0x0F];
                strHex += (TCHAR)g_szHexDigits[abHash[i] & 0x0F];
            }
        }
        CryptDestroyHash(hHash);
    }
    CryptReleaseContext(hProv, 0);
    return strHex;
}

CString CCrypto::HashPassword(LPCTSTR pszSalt, LPCTSTR pszPassword)
{
    CString strData;

    strData = (pszSalt != NULL) ? pszSalt : _T("");
    strData += (pszPassword != NULL) ? pszPassword : _T("");
    return Md5Hex(strData);
}

CString CCrypto::GenerateSalt()
{
    HCRYPTPROV hProv = 0;
    BYTE abRand[MDMS_SALT_LEN];
    CString strSalt;
    BOOL bOk = FALSE;
    int i;

    if (CryptAcquireContext(&hProv, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT))
    {
        bOk = CryptGenRandom(hProv, MDMS_SALT_LEN, abRand);
        CryptReleaseContext(hProv, 0);
    }
    if (!bOk)
    {
        srand((unsigned)GetTickCount());
        for (i = 0; i < MDMS_SALT_LEN; i++)
            abRand[i] = (BYTE)(rand() & 0xFF);
    }
    for (i = 0; i < MDMS_SALT_LEN; i++)
        strSalt += (TCHAR)g_szHexDigits[abRand[i] & 0x0F];
    return strSalt;
}

BOOL CCrypto::HashesEqual(const CString& a, const CString& b)
{
    int nDiff = a.GetLength() ^ b.GetLength();
    int nMax = (a.GetLength() > b.GetLength()) ? a.GetLength() : b.GetLength();
    int i;

    for (i = 0; i < nMax; i++)
    {
        TCHAR ca = (i < a.GetLength()) ? a[i] : (TCHAR)0;
        TCHAR cb = (i < b.GetLength()) ? b[i] : (TCHAR)0;
        nDiff |= (ca ^ cb);
    }
    return nDiff == 0;
}

BOOL CCrypto::CheckPasswordPolicy(LPCTSTR pszPassword, LPCTSTR pszUserName, int nMinLength, CString& strReason)
{
    CString strPw(pszPassword != NULL ? pszPassword : _T(""));
    BOOL bLetter = FALSE;
    BOOL bOther = FALSE;
    int i;

    if (nMinLength < MDMS_MIN_PASSWORD_LEN)
        nMinLength = MDMS_MIN_PASSWORD_LEN;
    if (strPw.GetLength() < nMinLength)
    {
        strReason.Format(_T("Password must be at least %d characters."), nMinLength);
        return FALSE;
    }
    if (strPw.GetLength() > MDMS_MAX_PASSWORD_LEN)
    {
        strReason.Format(_T("Password must be at most %d characters."), MDMS_MAX_PASSWORD_LEN);
        return FALSE;
    }
    if (pszUserName != NULL && lstrcmpi(pszUserName, strPw) == 0)
    {
        strReason = _T("Password must not equal the user name.");
        return FALSE;
    }
    for (i = 0; i < strPw.GetLength(); i++)
    {
        TCHAR ch = strPw[i];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'))
            bLetter = TRUE;
        else
            bOther = TRUE;
    }
    if (!bLetter || !bOther)
    {
        strReason = _T("Password must contain a letter and a digit or symbol.");
        return FALSE;
    }
    strReason.Empty();
    return TRUE;
}
