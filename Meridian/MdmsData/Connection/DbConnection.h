// DbConnection.h : one ODBC connection (MFC CDatabase) plus nested-safe transaction scope.
//
// Threading rule (docs/memory-ownership.md): a CDbConnection belongs to exactly one thread.  Worker
// threads open their own connection; connections are never passed between threads.
//
#if !defined(MDMS_DBCONNECTION_H__INCLUDED_)
#define MDMS_DBCONNECTION_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afxdb.h>
#include "MdmsData/Dialect/SqlDialect.h"

class MDMSDATA_API CDbConnection
{
public:
    CDbConnection();
    ~CDbConnection();

    // Opens the profile named in config (Jet .mdb file or SQL Server).  Throws CDataException on failure.
    void Open();
    // Opens with an explicit ODBC connection string (used by tests and the admin tool).
    void OpenWith(EDbProfile eProfile, LPCTSTR pszConnectString);
    void Close();
    BOOL IsOpen() const;

    const CSqlDialect& Dialect() const { return m_dialect; }
    CDatabase*         GetDatabase()   { return &m_db; }

    // Statements.  All convert CDBException into CDataException (SQL text is attached, values included).
    long    Execute(LPCTSTR pszSql);                                  // INSERT/UPDATE/DELETE, returns nothing useful in ODBC 2 drivers
    long    InsertGetId(LPCTSTR pszInsertSql);                        // runs the INSERT and returns @@IDENTITY
    long    QueryLong(LPCTSTR pszSql, long lDefault);                 // first column of first row
    double  QueryDouble(LPCTSTR pszSql, double dDefault);
    CString QueryString(LPCTSTR pszSql, LPCTSTR pszDefault);
    BOOL    Exists(LPCTSTR pszSql);                                   // true if the query returns a row

    // Transactions (use CDbTransaction rather than calling these directly).
    void BeginTransaction();
    void CommitTransaction();
    void RollbackTransaction();
    int  GetTransactionDepth() const { return m_nDepth; }

    static CString BuildJetConnectString(LPCTSTR pszFile);
    static CString BuildJetAceConnectString(LPCTSTR pszFile);   // fallback: Access Database Engine driver
    static CString BuildSqlServerConnectString(LPCTSTR pszServer, LPCTSTR pszDatabase, BOOL bIntegrated,
                                               LPCTSTR pszUser, LPCTSTR pszPassword);

    CString GetLastSql() const { return m_strLastSql; }
    DWORD   GetStatementCount() const { return m_dwStatements; }

private:
    CDbConnection(const CDbConnection&);
    CDbConnection& operator=(const CDbConnection&);

    CDatabase  m_db;
    CSqlDialect m_dialect;
    int        m_nDepth;
    BOOL       m_bRealTransaction;    // FALSE when the driver cannot do transactions (depth is still counted)
    CString    m_strLastSql;
    DWORD      m_dwStatements;
};

// Scope guard.  The outermost scope owns the real transaction; inner scopes only count.
// If Commit() was not called the destructor rolls the outermost transaction back.
class MDMSDATA_API CDbTransaction
{
public:
    CDbTransaction(CDbConnection* pConn);
    ~CDbTransaction();
    void Commit();
    BOOL IsOutermost() const { return m_bOutermost; }

private:
    CDbConnection* m_pConn;
    BOOL           m_bOutermost;
    BOOL           m_bCommitted;
};

#endif // !defined(MDMS_DBCONNECTION_H__INCLUDED_)
