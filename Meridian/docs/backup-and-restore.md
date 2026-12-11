# Backup and Restore

Meridian DMS is a training sample; this procedure shows what would need protecting. Only the "reset" path below
(recreating `meridian.mdb`) has been exercised.

## What holds state

| Item | Location | Back up? |
|---|---|---|
| Business data (Jet profile) | `data\meridian.mdb` (plus a transient `meridian.ldb` lock file while open) | Yes, cold copy |
| Business data (SQL Server profile) | the `Meridian` database | Yes, with SQL Server tools (not tested here) |
| Configuration | `config\MeridianDMS.ini`, `config\permissions.ini` | Yes. Never contains a password in the Jet profile; SQL authentication credentials, if you add them, would be in the ini and must be protected |
| Logs | `logs\mdms-*.log` | Optional; the business history is in `AUDIT_LOG` and `LOGIN_HISTORY` |
| Generated artefacts | `compat\vs2022\bin`, `obj`, `logs\build-*.log` | No, they are rebuilt (all listed in `.gitignore`) |
| Source of truth for schema and seed | `tools\schema_def.py`, `tools\generate_seed.py`, `database\*\*.sql`, `database\seed\*.csv` | Yes, in version control |

## Jet file: cold backup

1. Close every Meridian program that has the database open (the `.ldb` file disappears when the last user leaves).
2. Copy `data\meridian.mdb` to a dated name, for example `data\backup\meridian-20261210.mdb`.
3. Optionally compact it (`Compact and Repair` in Access, or the Jet `JRO.JetEngine.CompactDatabase` call); the
   project has no compact script.

Do not copy the file while the application is running; a hot copy may be inconsistent. There is no write-ahead
log in Jet, so a crash during a write can leave the file needing repair.

## Restore

1. Close the application.
2. Rename the current `data\meridian.mdb` and copy the backup into its place.
3. Start the application, sign in, and check the dashboard counts and the newest rows of the audit log.

## Reset to the seed data

```
powershell -ExecutionPolicy Bypass -File scripts\create-database.ps1 -Force
```

This deletes `data\meridian.mdb` and recreates it from `database\jet\*.sql`. All changes are lost; that includes
changed passwords, locked accounts, and audit rows. It finishes with `Admin password hash check: OK`.
To drop the objects in an existing database instead, run `database\jet\drop-schema.sql` (Jet) or
`database\sqlserver\drop-schema.sql` (destructive; "does not exist" errors are expected on an empty database).

## SQL Server profile

Use `BACKUP DATABASE Meridian TO DISK = '...'` and `RESTORE DATABASE`, with the account named in the connection
settings. Restore into an empty database created with `database\sqlserver\schema.sql`. These steps are untested.

## Seed data are not a backup

`database\seed\*.csv` and `seed.sql` hold only the 29 demo tables (920 rows). Anything created in the running
application is outside them.
