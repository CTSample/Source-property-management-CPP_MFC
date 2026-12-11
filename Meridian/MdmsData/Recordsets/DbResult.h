// DbResult.h : forward-only reader over a SELECT, built on MFC CRecordset with dynamic column binding.
//
// Every value is fetched as text, ONCE per row and in column order (forward-only cursors and the Jet driver
// do not allow reading a column twice), cached, and converted by the typed getters.  NULL is returned as an
// empty string, so IsNull() is true for NULL and for an empty string; no table here relies on the difference.
//
#if !defined(MDMS_DBRESULT_H__INCLUDED_)
#define MDMS_DBRESULT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CDbConnection;

class MDMSDATA_API CDbResult
{
public:
    CDbResult(CDbConnection* pConn);
    ~CDbResult();

    void    Open(LPCTSTR pszSql);          // throws CDataException
    void    Close();
    BOOL    IsOpen() const;
    BOOL    IsEof() const;
    void    MoveNext();
    int     GetColumnCount() const;

    BOOL         IsNull(int nCol);
    CString      GetString(int nCol);
    long         GetLong(int nCol);
    double       GetDouble(int nCol);
    COleCurrency GetCurrency(int nCol);
    COleDateTime GetDate(int nCol);        // status null when the column is NULL
    BOOL         GetBool(int nCol);

private:
    CDbResult(const CDbResult&);
    CDbResult& operator=(const CDbResult&);

    void LoadRow();                        // caches every column of the current row

    CDbConnection* m_pConn;
    CRecordset*    m_pRs;
    CString        m_strSql;
    CStringArray   m_values;               // current row, one entry per column
};

#endif // !defined(MDMS_DBRESULT_H__INCLUDED_)
