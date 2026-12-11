// CsvFile.h : RFC 4180 style CSV helpers used by report export, EDI import and the seed loader.
//
#if !defined(MDMS_CSVFILE_H__INCLUDED_)
#define MDMS_CSVFILE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class MDMSCOMMON_API CCsv
{
public:
    // Quotes a field when it contains a comma, quote, CR or LF; doubles embedded quotes.
    static CString EscapeField(LPCTSTR pszField);

    // Joins fields into one record (no line terminator).
    static CString FormatLine(const CStringArray& fields);

    // Splits one record into fields.  Handles quoted fields with embedded commas and doubled quotes.
    // Returns FALSE when a quote is left open (the line continues on the next physical line).
    static BOOL ParseLine(LPCTSTR pszLine, CStringArray& fields);
};

// Sequential writer: header row, then records.  Lines end with CRLF.
class MDMSCOMMON_API CCsvWriter
{
public:
    CCsvWriter();
    ~CCsvWriter();

    BOOL Open(LPCTSTR pszPath);
    void Close();
    BOOL WriteRow(const CStringArray& fields);
    BOOL WriteRow2(LPCTSTR pszA, LPCTSTR pszB);
    int  GetRowCount() const { return m_nRows; }

private:
    CCsvWriter(const CCsvWriter&);             // not copyable (owns a file)
    CCsvWriter& operator=(const CCsvWriter&);
    CStdioFile m_file;
    BOOL       m_bOpen;
    int        m_nRows;
};

// Sequential reader that joins physical lines while a quoted field is open.
class MDMSCOMMON_API CCsvReader
{
public:
    CCsvReader();
    ~CCsvReader();

    BOOL Open(LPCTSTR pszPath);
    void Close();
    BOOL ReadRow(CStringArray& fields);     // FALSE at end of file
    int  GetRowNumber() const { return m_nRow; }

private:
    CCsvReader(const CCsvReader&);             // not copyable (owns a file)
    CCsvReader& operator=(const CCsvReader&);
    CStdioFile m_file;
    BOOL       m_bOpen;
    int        m_nRow;
};

#endif // !defined(MDMS_CSVFILE_H__INCLUDED_)
