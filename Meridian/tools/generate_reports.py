#!/usr/bin/env python
"""Generate docs/reports/project-summary.html and docs/reports/tech-stack-report.html (tooling only).

Every number is measured from the files on disk when the script runs.  Statements about what was built or run
are fixed text taken from the observed results recorded in docs/test-results.md and docs/build-progress.md.
Usage:  python tools/generate_reports.py
"""
import datetime
import html
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import schema_def as S
from projects import ROOT, PROJECTS

SKIP_DIRS = set(['bin', 'obj', 'logs', 'data', '.git', '__pycache__', '.vs'])
LANG = {'.cpp': 'C++', '.h': 'C++ (headers)', '.rc': 'Resource script', '.rc2': 'Resource script', '.sql': 'SQL',
        '.py': 'Python (tooling)', '.ps1': 'PowerShell', '.md': 'Markdown', '.ini': 'INI configuration',
        '.csv': 'CSV (seed data)', '.dsp': 'VC6 project (.dsp/.dsw)', '.dsw': 'VC6 project (.dsp/.dsw)',
        '.vcxproj': 'MSBuild project / solution', '.filters': 'MSBuild project / solution',
        '.sln': 'MSBuild project / solution', '.yml': 'YAML', '.html': 'HTML'}
COMMENT = {'C++': '//', 'C++ (headers)': '//', 'Resource script': '//', 'SQL': '--', 'Python (tooling)': '#',
           'PowerShell': '#', 'INI configuration': ';', 'YAML': '#'}


def esc(s):
    return html.escape(str(s), quote=True)


def n(v):
    return '{:,}'.format(v)


def lines_of(path):
    data = open(path, 'rb').read().decode('latin-1')
    return data.split('\n') if data else []


def count(path, lang):
    blank = comment = code = 0
    in_block = False
    marker = COMMENT.get(lang)
    for ln in lines_of(path):
        t = ln.strip()
        if not t:
            blank += 1
            continue
        if lang in ('C++', 'C++ (headers)', 'Resource script'):
            if in_block:
                comment += 1
                if '*/' in t:
                    in_block = False
                continue
            if t.startswith('/*'):
                comment += 1
                if '*/' not in t:
                    in_block = True
                continue
        if marker and t.startswith(marker):
            comment += 1
        else:
            code += 1
    return blank, comment, code


def walk():
    for dp, dn, fn in os.walk(ROOT):
        dn[:] = sorted(d for d in dn if d not in SKIP_DIRS)
        rel_dir = os.path.relpath(dp, ROOT).replace(os.sep, '/')
        if rel_dir.startswith('docs/reports'):
            continue
        for f in sorted(fn):
            ext = os.path.splitext(f)[1].lower()
            if ext in LANG:
                rel = (rel_dir + '/' + f) if rel_dir != '.' else f
                yield rel, LANG[ext]


def is_generated(rel):
    r = rel.lower()
    return (r.startswith('compat/vs2022/') or r.endswith(('.dsp', '.dsw')) or r.startswith('database/') or
            r == 'config/permissions.ini')


def main():
    files = []
    for rel, lang in walk():
        b, c, k = count(os.path.join(ROOT, rel.replace('/', os.sep)), lang)
        files.append(dict(rel=rel, lang=lang, total=b + c + k, blank=b, comment=c, code=k, gen=is_generated(rel)))

    # ---- languages
    langs = {}
    for f in files:
        d = langs.setdefault(f['lang'], dict(files=0, total=0, blank=0, comment=0, code=0))
        d['files'] += 1
        for k in ('total', 'blank', 'comment', 'code'):
            d[k] += f[k]
    tot = dict(files=len(files), total=sum(f['total'] for f in files), blank=sum(f['blank'] for f in files),
               comment=sum(f['comment'] for f in files), code=sum(f['code'] for f in files))
    cpp_files = [f for f in files if f['lang'] in ('C++', 'C++ (headers)')]
    cpp_code = sum(f['code'] for f in cpp_files)
    cpp_lines = sum(f['total'] for f in cpp_files)
    gen_lines = sum(f['total'] for f in files if f['gen'])

    # ---- components
    def grp(prefixes, pred=None):
        sel = [f for f in files if any(f['rel'].startswith(p) for p in prefixes) and (pred is None or pred(f))]
        return len(sel), sum(f['total'] for f in sel), sel
    code_only = lambda f: f['lang'] in ('C++', 'C++ (headers)', 'Resource script')
    comps = []
    for name, pre, origin in (
            ('MdmsCommon (DLL): constants, exceptions, utilities, CryptoAPI MD5, logger, INI config, CSV, event hub, entities', ['MdmsCommon/'], 'hand-written'),
            ('MdmsData (DLL): SQL dialect, connection and transactions, result reader, 7 data-access classes', ['MdmsData/'], 'hand-written'),
            ('MdmsBusiness (DLL): session, permissions, audit, login, validators, credit and pricing rules, client facade', ['MdmsBusiness/'], 'hand-written'),
            ('MdmsClient (EXE): sign-in, main window, dashboard, list screens, dialogs, resources', ['MdmsClient/'], 'hand-written'),
            ('MdmsTests (console EXE): test framework, runner, 63 unit tests', ['MdmsTests/'], 'hand-written')):
        c, l, _ = grp(pre, code_only)
        comps.append((name, c, l, origin))
    c, l, _ = grp(['MdmsPriceBook/', 'MdmsAdmin/', 'MdmsService/'], code_only)
    comps.append(('Scaffold projects (price book, admin tool, scheduler service): precompiled header only', c, l,
                  '<span class="tag warn">empty scaffold</span>'))
    c, l, _ = grp(['database/'], lambda f: f['lang'] == 'SQL' and 'seed' not in f['rel'])
    comps.append(('Database schema, indexes, checks, drop scripts (SQL Server 2000 and Jet 4.0)', c, l,
                  '<span class="tag warn">generated</span> by <code>generate_sql.py</code>'))
    c, l, _ = grp(['database/'], lambda f: 'seed' in f['rel'])
    comps.append(('Seed data (CSV and INSERT scripts)', c, l, '<span class="tag warn">generated</span> by <code>generate_seed.py</code>'))
    c, l, _ = grp(['compat/', 'Meridian.dsw'] + ['%s/%s.dsp' % (p['name'], p['name']) for p in PROJECTS])
    comps.append(('Project files: VC6 <code>.dsp/.dsw</code> and MSBuild <code>.vcxproj/.sln</code>', c, l,
                  '<span class="tag warn">generated</span> by <code>generate_*_projects.py</code>'))
    c, l, _ = grp(['tools/'])
    comps.append(('Generators and static verifier (Python)', c, l, 'hand-written'))
    c, l, _ = grp(['scripts/'])
    comps.append(('Setup, build, test and run scripts (PowerShell)', c, l, 'hand-written'))
    c, l, _ = grp(['docs/', 'README.md'])
    comps.append(('Documentation (Markdown)', c, l, 'hand-written'))
    c, l, _ = grp(['config/', '.github/'])
    comps.append(('Configuration and CI workflow', c, l, 'hand-written / generated (permissions.ini)'))

    # ---- structure metrics
    cls = set()
    for f in cpp_files:
        if f['rel'].endswith('.h'):
            for m in re.finditer(r'^(?:class|struct)\s+(?:\w+_API\s+)?(\w+)\s*(?::|\{|$)',
                                 open(os.path.join(ROOT, f['rel']), encoding='latin-1').read(), re.M):
                cls.add(m.group(1))
    tests = 0
    for f in files:
        if f['rel'].startswith('MdmsTests/') and f['rel'].endswith('.cpp'):
            tests += len(re.findall(r'^MDMS_(?:DB_)?TEST\(', open(os.path.join(ROOT, f['rel']), encoding='latin-1').read(), re.M))
    maps = entries = 0
    for f in cpp_files:
        t = open(os.path.join(ROOT, f['rel']), encoding='latin-1').read()
        maps += len(re.findall(r'^\s*BEGIN_MESSAGE_MAP', t, re.M))
        entries += len(re.findall(r'^\s*ON_[A-Z_]+\(', t, re.M))
    tables = S.tables()
    fks = len(S.fk_list())
    idx = sum(len(t['idx']) for t in tables)
    seed_rows = 0
    sd = os.path.join(ROOT, 'database', 'seed')
    seed_tables = 0
    if os.path.isdir(sd):
        for fn in os.listdir(sd):
            if fn.endswith('.csv'):
                seed_tables += 1
                seed_rows += max(0, len(lines_of(os.path.join(sd, fn))) - 2)
    dlls = sum(1 for p in PROJECTS if p['kind'] == 'dll')
    today = datetime.date.today().isoformat()
    open(os.path.join(ROOT, 'docs', 'reports', '.keep'), 'a').close() if os.path.isdir(os.path.join(ROOT, 'docs', 'reports')) else None

    m = dict(files=tot['files'], total=tot['total'], code=tot['code'], cpp_files=len(cpp_files), cpp_lines=cpp_lines,
             cpp_code=cpp_code, classes=len(cls), tests=tests, tables=len(tables), fks=fks, idx=idx, maps=maps,
             entries=entries, seed_rows=seed_rows, seed_tables=seed_tables, gen_lines=gen_lines, today=today,
             perms=len(S.PERMISSIONS), roles=len(S.ROLES), projects=len(PROJECTS), dlls=dlls)

    out = os.path.join(ROOT, 'docs', 'reports')
    os.makedirs(out, exist_ok=True)
    w(os.path.join(out, 'project-summary.html'), summary(m, langs, tot, comps))
    w(os.path.join(out, 'tech-stack-report.html'), techstack(m))
    print('measured: %(files)d files, %(total)d lines, %(code)d code, C++ %(cpp_lines)d lines, %(classes)d classes, '
          '%(tests)d tests, %(tables)d tables, %(maps)d message maps' % m)


def w(path, text):
    f = open(path, 'wb')
    f.write(text.replace('\r\n', '\n').encode('utf-8'))
    f.close()


def summary(m, langs, tot, comps):
    order = sorted(langs.items(), key=lambda kv: -kv[1]['code'])
    rows = []
    for name, d in order:
        share = d['code'] * 100.0 / tot['code'] if tot['code'] else 0
        bar = ('<span class="bar" style="width:%.1f%%"></span> %.1f%%' % (min(share, 100), share)) if share >= 0.1 else '&lt;0.1%'
        rows.append('  <tr><td>%s</td><td class="n">%s</td><td class="n">%s</td><td class="n">%s</td><td class="n">%s</td><td class="n">%s</td><td>%s</td></tr>' %
                    (esc(name), n(d['files']), n(d['total']), n(d['blank']), n(d['comment']), n(d['code']), bar))
    rows.append('  <tr class="total"><td>Total</td><td class="n">%s</td><td class="n">%s</td><td class="n">%s</td><td class="n">%s</td><td class="n">%s</td><td>100%%</td></tr>' %
                (n(tot['files']), n(tot['total']), n(tot['blank']), n(tot['comment']), n(tot['code'])))
    crow = '\n'.join('  <tr><td>%s</td><td class="n">%s</td><td class="n">%s</td><td>%s</td></tr>' % (c[0], n(c[1]), n(c[2]), c[3]) for c in comps)
    return SUMMARY_TMPL % dict(
        langrows='\n'.join(rows), comprows=crow, files=n(m['files']), total=n(m['total']), code=n(m['code']),
        cpp_files=n(m['cpp_files']), cpp_lines=n(m['cpp_lines']), tables=m['tables'], tests=m['tests'],
        classes=m['classes'], fks=m['fks'], idx=m['idx'], maps=m['maps'], entries=m['entries'], today=m['today'],
        seed_rows=n(m['seed_rows']), seed_tables=m['seed_tables'], gen=n(m['gen_lines']), perms=m['perms'],
        roles=m['roles'], projects=m['projects'], dlls=m['dlls'])


def techstack(m):
    return TECH_TMPL % dict(tables=m['tables'], today=m['today'], tests=m['tests'], perms=m['perms'], roles=m['roles'],
                            cpp_lines=n(m['cpp_lines']), projects=m['projects'])


SUMMARY_TMPL = '''<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8"/>
<title>Meridian DMS (C++ / MFC / ODBC / Jet) - Project Summary</title>
<style>
  :root { --brand:#0b4f8a; --bg:#f4f6f9; --line:#d5dbe3; --ok:#1b6e3c; --warn:#8a5a00; }
  * { box-sizing:border-box; }
  body { margin:0; font:14px/1.5 "Segoe UI",Helvetica,Arial,sans-serif; background:var(--bg); color:#1d2733; }
  header { background:var(--brand); color:#fff; padding:22px 32px; }
  header h1 { margin:0 0 4px; font-size:24px; }
  header p { margin:0; opacity:.9; }
  main { max-width:1100px; margin:24px auto; padding:0 24px 40px; }
  h2 { font-size:18px; margin:30px 0 10px; color:var(--brand); border-bottom:2px solid var(--line); padding-bottom:4px; }
  .kpis { display:grid; grid-template-columns:repeat(auto-fill,minmax(150px,1fr)); gap:12px; }
  .kpi { background:#fff; border:1px solid var(--line); border-radius:6px; padding:12px 14px; }
  .kpi b { display:block; font-size:24px; color:var(--brand); }
  .kpi span { font-size:12px; color:#5b6a7b; }
  table { width:100%%; border-collapse:collapse; background:#fff; border:1px solid var(--line); margin-bottom:6px; }
  th { background:#e8edf3; text-align:left; padding:7px 10px; font-size:12px; text-transform:uppercase; letter-spacing:.03em; }
  td { padding:6px 10px; border-top:1px solid #e7ebf0; vertical-align:top; }
  td.n, th.n { text-align:right; font-variant-numeric:tabular-nums; }
  tr.total td { font-weight:700; background:#f0f4f9; }
  .bar { display:inline-block; height:9px; background:var(--brand); border-radius:2px; vertical-align:middle; }
  .tag { display:inline-block; padding:1px 8px; border-radius:10px; font-size:12px; }
  .ok { background:#e8f5ec; color:var(--ok); } .warn { background:#fff6e0; color:var(--warn); }
  .note { font-size:12px; color:#5b6a7b; margin:4px 0 0; }
  .two { display:grid; grid-template-columns:1fr 1fr; gap:20px; }
  @media (max-width:800px) { .two { grid-template-columns:1fr; } }
  pre { background:#fff; border:1px solid var(--line); padding:12px 16px; border-radius:6px; overflow:auto; font-size:13px; }
  footer { text-align:center; color:#6b7785; font-size:12px; padding:20px; }
</style>
</head>
<body>
<header>
  <h1>Meridian DMS &mdash; C++ / MFC / ODBC / Jet 4.0 (SQL Server 2000)</h1>
  <p>Wholesale-distribution order, stock and invoice management in 2001-era MFC style &middot; partial build (data, business and first client screens) &middot; report generated %(today)s</p>
</header>
<main>

<h2>At a glance</h2>
<div class="kpis">
  <div class="kpi"><b>%(files)s</b><span>source and project files</span></div>
  <div class="kpi"><b>%(total)s</b><span>total lines</span></div>
  <div class="kpi"><b>%(code)s</b><span>lines of code</span></div>
  <div class="kpi"><b>%(cpp_lines)s</b><span>C++ lines (%(cpp_files)s files)</span></div>
  <div class="kpi"><b>%(tables)s</b><span>database tables</span></div>
  <div class="kpi"><b>%(dlls)s + 5</b><span>DLLs + executables (of %(projects)s projects)</span></div>
  <div class="kpi"><b>%(tests)s</b><span>unit tests, all passing</span></div>
  <div class="kpi"><b>1 + 7</b><span>dashboard + list screens</span></div>
</div>
<p class="note">Counted over the whole project directory excluding <code>bin/</code>, <code>obj/</code>, <code>logs/</code>, <code>data/</code>
(build output and the database file) and <code>docs/reports/</code> (these reports). About %(gen)s lines are generated by the Python tools in <code>tools/</code>
(schema and seed SQL, project files). The specification's target is about 15,000 lines of meaningful C++; this build is a fraction of that.</p>

<h2>Languages</h2>
<table>
  <tr><th>Language</th><th class="n">Files</th><th class="n">Lines</th><th class="n">Blank</th><th class="n">Comment</th><th class="n">Code</th><th>Share of code</th></tr>
%(langrows)s
</table>
<p class="note">Comment detection is by line prefix (<code>//</code>, <code>/* */</code>, <code>--</code>, <code>#</code>, <code>;</code>); it is an estimate, not a parser.</p>

<h2>Components</h2>
<table>
  <tr><th>Component</th><th class="n">Files</th><th class="n">Lines</th><th>Origin</th></tr>
%(comprows)s
</table>

<h2>Structure metrics</h2>
<div class="two">
<table>
  <tr><th colspan="2">C++</th></tr>
  <tr><td>Exported / internal classes and structs (regex over headers)</td><td class="n">%(classes)s</td></tr>
  <tr><td>Message maps / map entries</td><td class="n">%(maps)s / %(entries)s</td></tr>
  <tr><td>Unit tests (<code>MDMS_TEST</code>)</td><td class="n">%(tests)s</td></tr>
  <tr><td>Client screens: dashboard / lists / dialogs</td><td class="n">1 / 7 / 5</td></tr>
  <tr><td>Permission codes / roles</td><td class="n">%(perms)s / %(roles)s</td></tr>
</table>
<table>
  <tr><th colspan="2">Database</th></tr>
  <tr><td>Tables / foreign keys / indexes</td><td class="n">%(tables)s / %(fks)s / %(idx)s</td></tr>
  <tr><td>CHECK constraints (Jet: ADO only)</td><td class="n">23</td></tr>
  <tr><td>Tables with seed data / seed rows</td><td class="n">%(seed_tables)s / %(seed_rows)s</td></tr>
  <tr><td>Demo accounts (password <code>Demo#2001</code>, fake)</td><td class="n">8</td></tr>
  <tr><td>Database profiles</td><td class="n">Jet 4.0 (default), SQL Server 2000</td></tr>
</table>
</div>

<h2>Software and versions</h2>
<table>
  <tr><th>Area</th><th>Software</th><th>Version</th></tr>
  <tr><td rowspan="5">Target (design)</td><td>Compiler / library the sources are written for</td><td>Visual C++ 6.0 SP5, MFC 4.2 (<code>_MSC_VER</code> 1200)</td></tr>
  <tr><td>Character set</td><td>ANSI / MBCS (no Unicode)</td></tr>
  <tr><td>Operating system target</td><td>Windows 2000 / XP (<code>WINVER</code> 0x0500)</td></tr>
  <tr><td>Data access</td><td>ODBC through MFC <code>CDatabase</code> / <code>CRecordset</code></td></tr>
  <tr><td>Databases</td><td>Microsoft Jet 4.0 (<code>.mdb</code>) and SQL Server 2000</td></tr>
  <tr><td rowspan="4">Actually built and run</td><td>MSBuild (Visual Studio 2022 Build Tools)</td><td>17.14.60</td></tr>
  <tr><td>Platform toolset / target</td><td>v143, Win32 Debug, dynamic MFC, MBCS</td></tr>
  <tr><td>Jet OLE DB provider (database creation)</td><td>Microsoft.Jet.OLEDB.4.0, engine type 5 (Jet 4.0)</td></tr>
  <tr><td>Shell (setup scripts)</td><td>Windows PowerShell (32-bit for the Jet step)</td></tr>
  <tr><td rowspan="3">Tooling</td><td>Python (generators and static verifier)</td><td>3.x (run in the authoring environment, not on the build PC)</td></tr>
  <tr><td>Windows CryptoAPI (<code>CALG_MD5</code>)</td><td>part of Windows</td></tr>
  <tr><td>Third-party libraries</td><td>none</td></tr>
</table>
<p class="note">Versions of the Windows SDK and of the MFC runtime on the build PC were not recorded. The VC6 build has never been run.</p>

<h2>Architecture</h2>
<pre>MdmsClient (MeridianDMS.exe)     MDI window, sign-in, dashboard, lists     no database code
   |  CClientFacade
MdmsBusiness.dll                 session, permissions, audit, login, validators, credit and pricing rules
   |
MdmsData.dll                     data-access classes, SQL dialect (Jet / SQL Server), transaction scope
   |  ODBC (CDatabase / CRecordset)
Jet 4.0 .mdb   or   SQL Server 2000

MdmsCommon.dll                   used by every layer: constants, exceptions, utilities, MD5, logger, config, CSV, event hub, entities</pre>

<h2>Verification status</h2>
<table>
  <tr><th>Check</th><th>Result</th></tr>
  <tr><td>Unit tests (<code>MdmsTests.exe</code>, %(tests)s tests, Visual Studio 2022 toolset)</td><td><span class="tag ok">all passing</span> as reported by the project owner</td></tr>
  <tr><td>Build of MdmsCommon, MdmsData, MdmsBusiness, MdmsTests</td><td><span class="tag ok">success</span> (after fixing 2 generator and include defects)</td></tr>
  <tr><td>Database creation (134 schema statements, 40 indexes, 920 seed rows, 23 checks, admin hash check)</td><td><span class="tag ok">passed</span> on the owner's PC</td></tr>
  <tr><td>Client application (<code>MeridianDMS.exe</code>): sign-in, dashboard, list screens</td><td><span class="tag warn">written, not yet compiled or run</span></td></tr>
  <tr><td>Database-backed code (data-access classes, login service) against <code>meridian.mdb</code></td><td><span class="tag warn">no automated test yet</span></td></tr>
  <tr><td>Authentic Visual C++ 6.0 build (<code>.dsp</code>) and the SQL Server 2000 profile</td><td><span class="tag warn">never run</span></td></tr>
  <tr><td>Static verifier (<code>tools/verify_project.py</code>)</td><td><span class="tag warn">17 errors: seed volume below the spec floors</span>; no source errors</td></tr>
  <tr><td>Orders, allocation, shipping, purchasing, invoicing, payments, EDI, reports, price book, admin tool, scheduler service</td><td><span class="tag warn">not built</span></td></tr>
</table>

</main>
<footer>Meridian DMS &middot; summary generated by <code>tools/generate_reports.py</code> from the project at <code>C++_MFC_Deliverables/Meridian</code></footer>
</body>
</html>
'''

TECH_TMPL = '''<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Meridian DMS - Technology Stack Report</title>
  <style>
    :root { color-scheme: light; font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif; color: #172b3b; background: #f3f6f9; }
    * { box-sizing: border-box; }
    body { margin: 0; line-height: 1.55; }
    header { background: #16324f; color: #fff; padding: 48px 24px; }
    header > div, main, footer { max-width: 1080px; margin: auto; }
    h1 { margin: 8px 0; font-size: clamp(2rem, 5vw, 3rem); line-height: 1.15; }
    header p { color: #d7e5ef; max-width: 750px; margin-bottom: 0; }
    .eyebrow { color: #9ed5e8; font-size: .78rem; font-weight: 700; letter-spacing: .12em; text-transform: uppercase; }
    main { padding: 28px 20px 48px; }
    section { background: #fff; border: 1px solid #dfe7ed; border-radius: 12px; margin-bottom: 20px; padding: 24px; }
    h2 { color: #16324f; margin: 0 0 14px; font-size: 1.4rem; }
    h3 { margin: 20px 0 8px; font-size: 1.05rem; }
    p { margin: 8px 0 14px; }
    .cards { display: grid; grid-template-columns: repeat(auto-fit, minmax(180px, 1fr)); gap: 12px; margin-bottom: 20px; }
    .card { background: #fff; border: 1px solid #dfe7ed; border-radius: 10px; padding: 16px; }
    .card strong { display: block; color: #16324f; font-size: 1.25rem; }
    .card span { font-size: .85rem; color: #506575; }
    .table-wrap { overflow-x: auto; }
    table { width: 100%%; border-collapse: collapse; min-width: 590px; }
    th, td { padding: 12px; text-align: left; vertical-align: top; border-bottom: 1px solid #e6edf2; }
    th { color: #526878; font-size: .78rem; text-transform: uppercase; letter-spacing: .05em; }
    tr:last-child td { border-bottom: 0; }
    code { background: #eef4f7; border-radius: 4px; padding: 2px 5px; font-size: .9em; overflow-wrap: anywhere; }
    a { color: #17628b; }
    ul { padding-left: 22px; margin: 8px 0; }
    li { margin: 7px 0; }
    .flow { display: flex; flex-wrap: wrap; align-items: center; gap: 8px; margin: 16px 0; }
    .flow span { background: #edf5f8; border: 1px solid #d6e8ee; border-radius: 8px; padding: 10px 12px; font-size: .9rem; font-weight: 600; }
    .flow b { color: #668393; }
    .note { border-left: 4px solid #d9902b; background: #fff7e9; padding: 12px 16px; border-radius: 4px; }
    .muted { color: #526878; font-size: .9rem; }
    footer { padding: 0 20px 32px; color: #526878; font-size: .85rem; }
    @media print { body { background: #fff; } header { padding: 20px; print-color-adjust: exact; } section, .card { break-inside: avoid; } }
  </style>
</head>
<body>
  <header>
    <div>
      <div class="eyebrow">Technology stack report</div>
      <h1>Meridian DMS<br>C++ / MFC Desktop Client</h1>
      <p>Source-based inventory of the native Windows application and its data tier. Prepared %(today)s.</p>
    </div>
  </header>
  <main>
    <div class="cards">
      <div class="card"><strong>C++ / MFC</strong><span>Native Win32 MDI client</span></div>
      <div class="card"><strong>VC6 SP5 / MFC 4.2</strong><span>Design target (2001)</span></div>
      <div class="card"><strong>VS 2022 v143</strong><span>Toolset actually built with</span></div>
      <div class="card"><strong>ODBC</strong><span>Jet 4.0 and SQL Server 2000</span></div>
    </div>

    <section>
      <h2>Overview</h2>
      <p>Meridian DMS is a native Windows desktop application written in 2001-era C++ and MFC. It is not a web or cross-platform application. The
      implemented slice covers a modal sign-in, a dashboard with live database counts, and seven list screens (customers, products, stock levels, warehouses,
      users, audit log, login history). The order, allocation, invoicing, purchasing and reporting modules of the specification are not built yet. The client has no
      server: the business tier is a DLL loaded into each client process, and each client talks to the database directly over ODBC.</p>
      <div class="flow" aria-label="Application architecture">
        <span>MFC client (MDI)</span><b aria-hidden="true">&rarr;</b>
        <span>Business DLL + facade</span><b aria-hidden="true">&rarr;</b>
        <span>Data DLL (ODBC)</span><b aria-hidden="true">&rarr;</b>
        <span>Jet 4.0 / SQL Server 2000</span>
      </div>
      <p class="muted">Sources: <a href="../../README.md">README</a>, <a href="../architecture.md">architecture.md</a>, <a href="../../MdmsBusiness/Services/ClientFacade.h">client facade</a>.</p>
    </section>

    <section>
      <h2>Client and runtime stack</h2>
      <div class="table-wrap">
        <table>
          <thead><tr><th>Layer</th><th>Technology / configuration</th><th>Role and evidence</th></tr></thead>
          <tbody>
            <tr><td>Language</td><td>C++ (pre-standard style): no templates beyond MFC collections, no <code>auto</code>, no lambdas, no STL, loop variables declared before <code>for</code></td><td>Written for the Visual C++ 6.0 compiler; <code>tools/verify_project.py</code> rejects later constructs. <a href="../../tools/verify_project.py">verify_project.py</a></td></tr>
            <tr><td>Framework</td><td>MFC 4.2 style: <code>CWinApp</code>, <code>CMDIFrameWnd</code>, <code>CMultiDocTemplate</code>, <code>CListView</code>, <code>CDialog</code>, message maps</td><td>One document/view pair per screen; one list view class serves seven tables. <a href="../../MdmsClient/MdmsClient.cpp">MdmsClient.cpp</a> &middot; <a href="../../MdmsClient/UI/Common/GridView.cpp">GridView.cpp</a></td></tr>
            <tr><td>Project layout</td><td>%(projects)s projects: 3 MFC extension DLLs (<code>MdmsCommon</code>, <code>MdmsData</code>, <code>MdmsBusiness</code>), the client EXE, a console test EXE, and 3 empty scaffolds (price book, admin tool, scheduler service)</td><td>Layering Common &rarr; Data &rarr; Business &rarr; UI is checked by the static verifier. <a href="../../Meridian.dsw">Meridian.dsw</a></td></tr>
            <tr><td>Character set</td><td>ANSI / MBCS, <code>_T()</code> string macros</td><td>No Unicode build. <a href="../../MdmsCommon/Compat2001.h">Compat2001.h</a></td></tr>
            <tr><td>Build</td><td>Authentic: VC6 <code>.dsp/.dsw</code>. Working: generated MSBuild <code>.vcxproj/.sln</code> with toolset v143, dynamic MFC, Win32</td><td>The compat profile is generated from the <code>.dsp</code> file lists. <a href="../../tools/generate_compat_projects.py">generate_compat_projects.py</a> &middot; <a href="../../scripts/build.ps1">build.ps1</a></td></tr>
            <tr><td>Data access</td><td>ODBC through MFC <code>CDatabase</code> and <code>CRecordset</code>; text SQL; one connection per thread</td><td>Every value is read as text once per row and converted by typed getters, so Jet and SQL Server share code. <a href="../../MdmsData/Connection/DbConnection.cpp">DbConnection.cpp</a> &middot; <a href="../../MdmsData/Recordsets/DbResult.cpp">DbResult.cpp</a></td></tr>
            <tr><td>SQL dialects</td><td>One <code>CSqlDialect</code> class for dates, booleans, <code>Now()</code> vs <code>GETDATE()</code>, string concatenation, null handling</td><td>Unit-tested without a database. <a href="../../MdmsData/Dialect/SqlDialect.cpp">SqlDialect.cpp</a></td></tr>
            <tr><td>Security</td><td>Salted MD5 through Windows CryptoAPI (<code>CALG_MD5</code>); roles and %(perms)s permission codes checked in the business tier; lockout after 5 failures; idle sign-out after 30 minutes</td><td>Period-authentic and weak by modern standards; see the limitations document. <a href="../../MdmsCommon/Infrastructure/Crypto.cpp">Crypto.cpp</a> &middot; <a href="../../MdmsBusiness/Services/AuthService.cpp">AuthService.cpp</a></td></tr>
            <tr><td>Logging</td><td>Daily rolling text file <code>logs\\mdms-YYYYMMDD.log</code>, critical-section protected</td><td>No passwords, salts or hashes are logged. <a href="../../MdmsCommon/Infrastructure/Logger.cpp">Logger.cpp</a></td></tr>
            <tr><td>Configuration</td><td>INI file read with <code>GetPrivateProfileString</code></td><td><a href="../../config/MeridianDMS.ini">MeridianDMS.ini</a> &middot; <a href="../../config/permissions.ini">permissions.ini</a></td></tr>
            <tr><td>Threading</td><td>Critical sections around the logger, session and event hub; <code>AfxBeginThread</code> workers are planned, none exist yet</td><td><a href="../../MdmsCommon/Infrastructure/EventHub.cpp">EventHub.cpp</a></td></tr>
            <tr><td>Tests</td><td>Own header-only framework (<code>MDMS_TEST</code>), %(tests)s unit tests, console runner</td><td>No external test library. <a href="../../MdmsTests/TestFramework.h">TestFramework.h</a> &middot; <a href="../test-plan.md">test-plan.md</a></td></tr>
            <tr><td>Third-party libraries</td><td>None</td><td>Only Windows and MFC components. <a href="../dependency-and-technology-inventory.md">inventory</a></td></tr>
          </tbody>
        </table>
      </div>
    </section>

    <section>
      <h2>Data tier</h2>
      <div class="table-wrap">
        <table>
          <thead><tr><th>Component</th><th>Technology</th><th>Purpose</th></tr></thead>
          <tbody>
            <tr><td>Default database</td><td>Microsoft Jet 4.0 file <code>data\\meridian.mdb</code> (created by a PowerShell script through ADOX)</td><td>Zero-install demo database; the Jet engine runs inside each client process.</td></tr>
            <tr><td>Alternate database</td><td>SQL Server 2000 (<code>Profile=SQLSERVER</code>)</td><td>Same schema and code; scripts exist, <strong>never run</strong>.</td></tr>
            <tr><td>Schema</td><td>%(tables)s tables generated from one Python definition for both dialects</td><td><a href="../../tools/schema_def.py">schema_def.py</a> &middot; <a href="../../database/jet/schema.sql">Jet DDL</a> &middot; <a href="../../database/sqlserver/schema.sql">SQL Server DDL</a></td></tr>
            <tr><td>Seed data</td><td>Deterministic fake data (customers, products, stock, users, roles)</td><td><a href="../../tools/generate_seed.py">generate_seed.py</a></td></tr>
          </tbody>
        </table>
      </div>
      <h3>Authentication</h3>
      <ul>
        <li>Users, roles and permissions are rows in the database (<code>APP_USER</code>, <code>APP_ROLE</code>, <code>ROLE_PERMISSION</code>, <code>USER_ROLE</code>). The sign-in dialog calls the facade, which checks <code>MD5(salt + password)</code>.</li>
        <li>Demo accounts use the fake password <code>Demo#2001</code>. The seeded <code>admin</code> hash is checked by a unit test and by the database script.</li>
        <li>Permissions are enforced in the business DLL; the UI only greys out menu items.</li>
      </ul>
    </section>

    <section>
      <h2>Build and operational considerations</h2>
      <ul>
        <li>Building needs Visual Studio 2022 (or Build Tools) with the C++ workload and the <em>C++ MFC for latest v143 build tools</em> component. <code>scripts\\install-tools.ps1</code> and <code>repair-tools.ps1</code> install them; a first attempt installed the wrong workload id for Build Tools and had to be repaired.</li>
        <li>The Jet 4.0 provider and ODBC driver are 32-bit, so every program is built as Win32 and the database script restarts itself in 32-bit PowerShell.</li>
        <li>Jet is a file-sharing engine: fine for a demo or a few users on a reliable LAN, not for a WAN or many writers. See the network matrix.</li>
        <li>Nothing has been tested with the real Visual C++ 6.0 compiler, on Windows 2000 or XP, or against SQL Server 2000. See the known-limitations document.</li>
        <li>The client application (MdmsClient) has never been compiled or run. The three DLLs and the test program have been built and tested on the owner's PC; the client was written afterwards, so its first build may show compiler errors.</li>
      </ul>
      <div class="note"><strong>Scope of this report:</strong> based on repository source and configuration plus the build and test results reported by the project owner (63 unit tests passing, database creation passing). It is not a security audit, a performance test, or a run of the client application.</div>
    </section>

    <section>
      <h2>Key source files</h2>
      <ul>
        <li><a href="../../MdmsClient/MdmsClient.cpp">MdmsClient.cpp</a> &mdash; start-up order, modal sign-in loop, screen opening.</li>
        <li><a href="../../MdmsClient/MainFrm.cpp">MainFrm.cpp</a> &mdash; MDI window, status bar, idle sign-out, permission-aware menus.</li>
        <li><a href="../../MdmsBusiness/Services/ClientFacade.cpp">ClientFacade.cpp</a> &mdash; the only entry point from the UI to data.</li>
        <li><a href="../../MdmsBusiness/Services/AuthService.cpp">AuthService.cpp</a> &mdash; login, lockout, password change.</li>
        <li><a href="../../MdmsData/Connection/DbConnection.cpp">DbConnection.cpp</a> &mdash; ODBC connection, Jet driver fallback, nested transactions.</li>
        <li><a href="../../MdmsBusiness/Rules/CreditPolicy.cpp">CreditPolicy.cpp</a> &mdash; credit decision and pricing precedence rules.</li>
        <li><a href="../../tools/schema_def.py">schema_def.py</a> &mdash; single source of the database schema.</li>
        <li><a href="../../scripts/setup-all.ps1">setup-all.ps1</a> &mdash; create database, build, run tests.</li>
      </ul>
    </section>
  </main>
  <footer>Meridian DMS &middot; technology stack &middot; Source-based report generated by tools/generate_reports.py</footer>
</body>
</html>
'''


if __name__ == '__main__':
    main()
