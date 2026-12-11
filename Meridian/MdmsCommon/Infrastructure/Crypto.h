// Crypto.h : salted MD5 password hashing through the Windows CryptoAPI (period-authentic, weak by modern standards).
//
// Contract shared with tools/generate_seed.py:
//     hash = lowercase-hex( MD5( salt + password ) )
// The seeded demo salt is the first 16 hex characters of MD5("mdms-demo:" + UserName).
// New users get a random 16-character salt from CCrypto::GenerateSalt().
// Passwords, salts and hashes must never be written to the log.
//
#if !defined(MDMS_CRYPTO_H__INCLUDED_)
#define MDMS_CRYPTO_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class MDMSCOMMON_API CCrypto
{
public:
    // Lowercase hex MD5 of an arbitrary byte string; returns "" if CryptoAPI is unavailable.
    static CString Md5Hex(const CString& strData);

    // MD5(salt + password) as 32 lowercase hex characters.
    static CString HashPassword(LPCTSTR pszSalt, LPCTSTR pszPassword);

    // 16 random characters from [0-9a-f] (CryptGenRandom, falling back to GetTickCount/rand mixing).
    static CString GenerateSalt();

    // Constant-length comparison of two hash strings (no early exit).
    static BOOL    HashesEqual(const CString& a, const CString& b);

    // Password policy of spec section 4.3: length >= minimum, not equal to the user name, one letter and one non-letter.
    static BOOL    CheckPasswordPolicy(LPCTSTR pszPassword, LPCTSTR pszUserName, int nMinLength, CString& strReason);
};

#endif // !defined(MDMS_CRYPTO_H__INCLUDED_)
