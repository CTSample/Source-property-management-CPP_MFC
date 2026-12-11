// CsvFile.cpp : implementation of CCsv, CCsvWriter and CCsvReader.
//
#include "stdafx.h"
#include "Infrastructure/CsvFile.h"
#include "MdmsConstants.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CString CCsv::EscapeField(LPCTSTR pszField)
{
    CString strIn(pszField != NULL ? pszField : _T(""));
    CString strOut;
    BOOL bQuote = FALSE;
    int i;

    for (i = 0; i < strIn.GetLength(); i++)
    {
        TCHAR ch = strIn[i];
        if (ch == ',' || ch == '"' || ch == '\r' || ch == '\n')
        {
            bQuote = TRUE;
            break;
        }
    }
    if (!bQuote)
        return strIn;
    strOut = _T("\"");
    for (i = 0; i < strIn.GetLength(); i++)
    {
        if (strIn[i] == '"')
            strOut += _T("\"\"");
        else
            strOut += strIn[i];
    }
    strOut += _T("\"");
    return strOut;
}

CString CCsv::FormatLine(const CStringArray& fields)
{
    CString str;
    int i;

    for (i = 0; i < fields.GetSize(); i++)
    {
        if (i > 0)
            str += ',';
        str += EscapeField(fields.GetAt(i));
    }
    return str;
}

BOOL CCsv::ParseLine(LPCTSTR pszLine, CStringArray& fields)
{
    CString strField;
    BOOL bInQuotes = FALSE;
    LPCTSTR p = pszLine;

    fields.RemoveAll();
    if (p == NULL)
        return TRUE;
    while (*p != '\0')
    {
        if (bInQuotes)
        {
            if (*p == '"')
            {
                if (*(p + 1) == '"')
                {
                    strField += '"';
                    p++;
                }
                else
                    bInQuotes = FALSE;
            }
            else
                strField += *p;
        }
        else if (*p == '"' && strField.IsEmpty())
            bInQuotes = TRUE;
        else if (*p == ',')
        {
            fields.Add(strField);
            strField.Empty();
        }
        else
            strField += *p;
        p++;
    }
    fields.Add(strField);
    return !bInQuotes;
}

/////////////////////////////////////////////////////////////////////////////
// CCsvWriter

CCsvWriter::CCsvWriter()
{
    m_bOpen = FALSE;
    m_nRows = 0;
}

CCsvWriter::~CCsvWriter()
{
    Close();
}

BOOL CCsvWriter::Open(LPCTSTR pszPath)
{
    Close();
    m_nRows = 0;
    m_bOpen = m_file.Open(pszPath, CFile::modeCreate | CFile::modeWrite | CFile::shareDenyWrite | CFile::typeBinary);
    return m_bOpen;
}

void CCsvWriter::Close()
{
    if (m_bOpen)
    {
        m_file.Close();
        m_bOpen = FALSE;
    }
}

BOOL CCsvWriter::WriteRow(const CStringArray& fields)
{
    CString str;

    if (!m_bOpen)
        return FALSE;
    str = CCsv::FormatLine(fields) + _T("\r\n");
    m_file.Write((LPCTSTR)str, str.GetLength());
    m_nRows++;
    return TRUE;
}

BOOL CCsvWriter::WriteRow2(LPCTSTR pszA, LPCTSTR pszB)
{
    CStringArray row;

    row.Add(pszA != NULL ? pszA : _T(""));
    row.Add(pszB != NULL ? pszB : _T(""));
    return WriteRow(row);
}

/////////////////////////////////////////////////////////////////////////////
// CCsvReader

CCsvReader::CCsvReader()
{
    m_bOpen = FALSE;
    m_nRow = 0;
}

CCsvReader::~CCsvReader()
{
    Close();
}

BOOL CCsvReader::Open(LPCTSTR pszPath)
{
    Close();
    m_nRow = 0;
    m_bOpen = m_file.Open(pszPath, CFile::modeRead | CFile::shareDenyWrite | CFile::typeText);
    return m_bOpen;
}

void CCsvReader::Close()
{
    if (m_bOpen)
    {
        m_file.Close();
        m_bOpen = FALSE;
    }
}

BOOL CCsvReader::ReadRow(CStringArray& fields)
{
    CString strLine;
    CString strAll;
    BOOL bFirst = TRUE;

    fields.RemoveAll();
    if (!m_bOpen)
        return FALSE;
    for (;;)
    {
        if (!m_file.ReadString(strLine))
        {
            if (bFirst)
                return FALSE;
            break;
        }
        if (!bFirst)
            strAll += _T("\n");
        strAll += strLine;
        bFirst = FALSE;
        if (strAll.GetLength() > MDMS_MAX_CSV_LINE * 16)
            break;
        if (CCsv::ParseLine(strAll, fields))
            break;
    }
    m_nRow++;
    return TRUE;
}
