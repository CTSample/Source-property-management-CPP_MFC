# Network and Firewall Matrix

Values are the defaults in `config\MeridianDMS.ini`. Host names are examples only (`*.example.test`).

| # | Source | Destination | Protocol | Port | Direction | Purpose | Configured by |
|---|---|---|---|---:|---|---|---|
| 1 | Client (`MeridianDMS.exe`) | Local disk | none | none | in-process | Jet profile with the default `JetFile=data\meridian.mdb`: no network traffic at all | `[Database] JetFile` |
| 2 | Client | File server | SMB over TCP | 445 | client to server | Jet profile when `JetFile` is a UNC path (`\\fileserver01.example.test\meridian\meridian.mdb`); the Jet engine runs in each client and locks the file over SMB | `[Database] JetFile` |
| 3 | Client | SQL Server 2000 | TDS over TCP | 1433 | client to DB | `Profile=SQLSERVER`, default instance. **Documented target, not tested.** | `[Database] Server` |
| 3a | Client | SQL Server named instance | UDP then TCP | 1434, dynamic | client to DB | Named instances resolve through the SQL Browser/Resolution service on UDP 1434 and use a dynamic TCP port unless fixed | SQL Server configuration |
| 4 | `MdmsSched.exe` (planned) | same as 1-3 | | | | The scheduler uses its own connection to the same database | same keys |
| 5 | Build PC | Microsoft download servers | HTTPS | 443 | outbound | `install-tools.ps1` and `repair-tools.ps1` (`aka.ms`, Visual Studio installer) | none |

## Notes

* There is no application server. Every client talks to the database directly; there are no listening ports and no
  server-to-client callbacks. The business tier is a DLL loaded into each client process.
* Jet is a file-sharing engine, not a server: it is acceptable for a demo or a handful of users on a reliable LAN,
  and not for a WAN or many concurrent writers. SMB signing, opportunistic locking and antivirus scanning of the
  `.mdb` and `.ldb` files all affect it.
* With the SQL Server profile, `IntegratedSecurity=1` uses the Windows account of the signed-in user; otherwise the
  `User` and `Password` keys would be needed in the ini file, which then must be protected.
* Nothing in the application uses HTTP, SMTP, LDAP or DNS beyond ordinary host name resolution. The planned EDI
  import reads files from a folder (`data\edi\inbox`), not from the network.
* ODBC connections to SQL Server are unencrypted unless the server enforces encryption; this reflects the target
  era, not a recommended design.

## Example rules (documentation address range)

```
allow tcp from 192.0.2.0/24 (client subnet)  to 192.0.2.40 (fileserver01.example.test)  port 445      # Jet over a share
allow tcp from 192.0.2.0/24 (client subnet)  to 192.0.2.30 (dbserver01.example.test)     port 1433     # SQL Server profile
deny  everything else
```

Quick checks from a client (PowerShell): `Test-NetConnection fileserver01.example.test -Port 445` and
`Test-NetConnection dbserver01.example.test -Port 1433`.
