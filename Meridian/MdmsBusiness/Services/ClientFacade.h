// ClientFacade.h : the only entry point the MFC client uses to reach data (UI -> Business -> Data layering).
//
// The facade owns the one database connection of the UI thread, performs the permission checks, and returns
// plain text/grid data so the UI never sees ODBC or SQL.  Every method catches exceptions and turns them into
// a readable message (the UI shows it); nothing here throws to the caller.
//
#if !defined(MDMS_CLIENTFACADE_H__INCLUDED_)
#define MDMS_CLIENTFACADE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CDbConnection;

// Screens that show a table of rows.
enum EGridKind
{
    MDMS_GRID_CUSTOMERS = 0,
    MDMS_GRID_PRODUCTS,
    MDMS_GRID_STOCK,
    MDMS_GRID_USERS,
    MDMS_GRID_AUDIT,
    MDMS_GRID_LOGINS,
    MDMS_GRID_WAREHOUSES,
    MDMS_GRID_COUNT
};

// Text table: column titles plus row-major cells.
class MDMSBUSINESS_API CGridData
{
public:
    CGridData() {}
    void    Clear();
    void    AddColumn(LPCTSTR pszTitle, BOOL bRightAlign);
    void    AddCell(LPCTSTR pszText);
    int     GetColumnCount() const { return m_columns.GetSize(); }
    int     GetRowCount() const;
    CString GetColumnTitle(int nCol) const;
    BOOL    IsRightAligned(int nCol) const;
    CString GetCell(int nRow, int nCol) const;

private:
    CGridData(const CGridData&);                // not copyable
    CGridData& operator=(const CGridData&);

    CStringArray m_columns;
    CByteArray   m_right;
    CStringArray m_cells;
};

// Key figures for the home dashboard.
struct SDashboardData
{
    long    lCustomers;
    long    lProducts;
    long    lSuppliers;
    long    lWarehouses;
    long    lUsers;
    long    lBelowReorder;
    double  dStockValue;
};

class MDMSBUSINESS_API CClientFacade
{
public:
    static CClientFacade* Instance();

    // ---- connection / session ----------------------------------------------------------------
    BOOL    Connect(CString& strError);
    void    Disconnect();
    BOOL    IsConnected() const { return m_pConn != NULL; }
    CString DescribeDatabase() const;                   // "Jet 4.0: ...\meridian.mdb"
    CString DescribeDatabaseShort() const;              // "Jet: meridian.mdb"

    // strError is a safe, generic message; bMustChange is TRUE when the user has to pick a new password.
    BOOL    Login(LPCTSTR pszUser, LPCTSTR pszPassword, CString& strError, BOOL& bMustChange);
    void    Logout();
    BOOL    ChangePassword(LPCTSTR pszOld, LPCTSTR pszNew, CString& strError);
    int     GetIdleLimitMinutes();

    // ---- data for the screens ----------------------------------------------------------------
    BOOL    GetDashboard(SDashboardData& data, CString& strError);
    BOOL    LoadGrid(EGridKind eKind, LPCTSTR pszFilter, CGridData& grid, CString& strError);
    BOOL    GetCustomerDetail(LPCTSTR pszCode, CString& strText, CString& strError);
    BOOL    GetProductDetail(LPCTSTR pszSku, CString& strText, CString& strError);

    static LPCTSTR GridTitle(EGridKind eKind);
    static LPCTSTR GridPermission(EGridKind eKind);
    static BOOL    GridIsSearchable(EGridKind eKind);

protected:
    CClientFacade();
    CClientFacade(const CClientFacade&);                // not copyable
    CClientFacade& operator=(const CClientFacade&);

    static CString ErrorText(CException* pEx);
    BOOL    RunGrid(LPCTSTR pszSql, LPCTSTR pszHeaders, LPCTSTR pszFormat, CGridData& grid);

    CDbConnection* m_pConn;
};

#endif // !defined(MDMS_CLIENTFACADE_H__INCLUDED_)
