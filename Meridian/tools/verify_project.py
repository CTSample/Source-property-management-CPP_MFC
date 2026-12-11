#!/usr/bin/env python
"""Static verifier for the Meridian DMS workspace (spec section 18.2).

Usage:  python tools/verify_project.py [--final]
Exit status is non-zero when any ERROR is found.  Without --final, metric floors
(check 11) and missing-docs (check 10) are reported as warnings.
"""
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from projects import PROJECTS, ROOT, project_dir, scan_files, by_name

FINAL = '--final' in sys.argv
errors = []
warnings = []
counts = {}


def err(check, msg):
    errors.append((check, msg))


def warn(check, msg):
    warnings.append((check, msg))


def rd(path):
    f = open(path, 'rb')
    data = f.read()
    f.close()
    try:
        return data.decode('latin-1')
    except Exception:
        return ''


def strip_comments_and_strings(src):
    """Blank out comments, string and char literals (keeps newlines) for token checks."""
    out = []
    i = 0
    n = len(src)
    while i < n:
        c = src[i]
        two = src[i:i + 2]
        if two == '//':
            while i < n and src[i] != '\n':
                i += 1
        elif two == '/*':
            i += 2
            while i < n and src[i:i + 2] != '*/':
                if src[i] == '\n':
                    out.append('\n')
                i += 1
            i += 2
        elif c == '"':
            out.append('""')
            i += 1
            while i < n and src[i] != '"':
                if src[i] == '\\':
                    i += 1
                i += 1
            i += 1
        elif c == "'":
            out.append("''")
            i += 1
            while i < n and src[i] != "'":
                if src[i] == '\\':
                    i += 1
                i += 1
            i += 1
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def all_code_files():
    res = []
    for p in PROJECTS:
        for rel in scan_files(p):
            if rel.lower().endswith(('.cpp', '.h')):
                res.append((p, rel, os.path.join(project_dir(p), rel.replace('/', os.sep))))
    return res


# ---------------------------------------------------------------- check 1
def check_projects():
    n = 0
    for p in PROJECTS:
        dsp = os.path.join(project_dir(p), p['name'] + '.dsp')
        if not os.path.exists(dsp):
            err(1, 'missing %s.dsp (run tools/generate_vc6_projects.py)' % p['name'])
            continue
        txt = rd(dsp)
        listed = set(m.group(1).replace('\\', '/').lower() for m in re.finditer(r'^SOURCE=\.\\(.+?)\r?$', txt, re.M))
        disk = set(f.lower() for f in scan_files(p))
        for f in sorted(disk - listed):
            err(1, '%s: file on disk not in .dsp: %s' % (p['name'], f))
        for f in sorted(listed - disk):
            err(1, '%s: .dsp lists missing file: %s' % (p['name'], f))
        n += len(disk)
    dsw = os.path.join(ROOT, 'Meridian.dsw')
    if not os.path.exists(dsw):
        err(1, 'missing Meridian.dsw')
    else:
        t = rd(dsw)
        for p in PROJECTS:
            if ('Project: "%s"' % p['name']) not in t:
                err(1, 'Meridian.dsw missing project %s' % p['name'])
    sln = os.path.join(ROOT, 'compat', 'vs2022', 'Meridian.sln')
    if not os.path.exists(sln):
        warn(1, 'compat/vs2022/Meridian.sln missing (run tools/generate_compat_projects.py)')
    counts[1] = n


# ---------------------------------------------------------------- check 2
def check_includes():
    guard_re = re.compile(r'#if\s+!defined\((AFX_|MDMS_)[A-Z0-9_]+\)')
    n = 0
    for p, rel, path in all_code_files():
        txt = rd(path)
        base = os.path.dirname(path)
        code = txt
        for m in re.finditer(r'^\s*#\s*include\s+"([^"]+)"', code, re.M):
            inc = m.group(1)
            cands = [os.path.join(base, inc), os.path.join(project_dir(p), inc), os.path.join(ROOT, inc)]
            for dep in p['deps']:
                cands.append(os.path.join(project_dir(by_name(dep)), inc))
            cands.append(os.path.join(project_dir(p), '..', inc))
            if not any(os.path.exists(c) for c in cands):
                err(2, '%s/%s: unresolved include "%s"' % (p['name'], rel, inc))
            n += 1
        if rel.lower().endswith('.cpp') and rel.lower() != 'stdafx.cpp':
            first = re.search(r'^\s*#\s*include\s+([<"][^>"]+[>"])', code, re.M)
            if not first or first.group(1).lower() != '"stdafx.h"':
                err(2, '%s/%s: first include must be "stdafx.h"' % (p['name'], rel))
        if rel.lower().endswith('.h') and rel.lower() != 'resource.h':
            if not guard_re.search(txt) or '#pragma once' not in txt:
                err(2, '%s/%s: missing VC6-style include guard + #pragma once' % (p['name'], rel))
            if re.search(r'^\s*using\s+namespace', txt, re.M):
                err(2, '%s/%s: using namespace in header' % (p['name'], rel))
    counts[2] = n


# ---------------------------------------------------------------- check 4
def check_message_maps():
    n = 0
    for p, rel, path in all_code_files():
        txt = rd(path)
        if 'BEGIN_MESSAGE_MAP' not in txt:
            continue
        b = len(re.findall(r'^\s*BEGIN_MESSAGE_MAP', txt, re.M))
        e = len(re.findall(r'^\s*END_MESSAGE_MAP', txt, re.M))
        if b != e:
            err(4, '%s/%s: BEGIN/END_MESSAGE_MAP mismatch' % (p['name'], rel))
        n += b
        for m in re.finditer(r'^\s*ON_[A-Z_]+\(([^;\n]*)\)\s*$', txt, re.M):
            args = m.group(1)
            parts = [a.strip() for a in args.split(',')]
            handler = parts[-1] if parts else ''
            if re.match(r'^[A-Za-z_]\w*$', handler) and handler not in ('0',) and not handler.isupper():
                err(4, '%s/%s: unqualified handler "%s" (use &CClass::%s)' % (p['name'], rel, handler, handler))
        markers = len(re.findall(r'//\{\{AFX_', txt))
        endm = len(re.findall(r'//\}\}AFX_', txt))
        if markers != endm:
            err(4, '%s/%s: ClassWizard marker imbalance (%d open, %d close)' % (p['name'], rel, markers, endm))
    counts[4] = n


# ---------------------------------------------------------------- check 5
FORBID_LAYER = {
    'ui': [r'#\s*include\s+<afxdb\.h>', r'#\s*include\s+<sql\w*\.h>', r'\bCDatabase\b', r'\bCRecordset\b',
           r'#\s*import\b', r'#\s*include\s+"Mdms(Data)?/'],
    'business': [r'\bCDialog\b', r'\bCView\b', r'\bCFormView\b', r'\bCFrameWnd\b', r'\bAfxMessageBox\b',
                 r'\bCDatabase\b', r'\bCRecordset\b', r'#\s*include\s+<afxdb\.h>'],
    'common': [r'\bCDialog\b', r'\bCView\b', r'\bAfxMessageBox\b', r'\bCDatabase\b', r'\bCRecordset\b',
               r'#\s*include\s+"MdmsData/', r'#\s*include\s+"MdmsBusiness/'],
    'data': [r'\bCDialog\b', r'\bCView\b', r'\bAfxMessageBox\b', r'#\s*include\s+"MdmsBusiness/'],
}
ADMIN_ALLOWED = ('odbcinst.h', 'winsvc.h')


def check_layering():
    n = 0
    for p, rel, path in all_code_files():
        layer = p['layer']
        pats = FORBID_LAYER.get(layer)
        if not pats:
            continue
        txt = strip_comments_and_strings(rd(path)) if False else rd(path)
        code = strip_comments_and_strings(txt)
        for pat in pats:
            src = txt if pat.startswith('#') else code
            if re.search(pat, src):
                err(5, '%s/%s: layering violation, pattern %s' % (p['name'], rel, pat))
        n += 1
    counts[5] = n


# ---------------------------------------------------------------- check 6
FORBID_TOKENS = [
    (r'\bCDialogEx\b', 'CDialogEx'), (r'\bCMFC\w+', 'CMFC*'), (r'\bnullptr\b', 'nullptr'),
    (r'\bauto\s+\w+\s*=', 'auto'), (r'\boverride\b', 'override'), (r'\b\w+_s\s*\(', '_s CRT function'),
    (r'\bTokenize\b', 'Tokenize'), (r'\.Trim\s*\(\s*\)', 'CString::Trim'), (r'\blong\s+long\b', 'long long'),
    (r'\bstd::', 'std::'), (r'\bCDaoDatabase\b', 'CDaoDatabase'), (r'\bCDaoRecordset\b', 'CDaoRecordset'),
    (r'\bstrsafe\b', 'strsafe'), (r'\bCWinAppEx\b', 'CWinAppEx'), (r'\bconstexpr\b', 'constexpr'),
    (r'\bunique_ptr\b|\bshared_ptr\b', 'smart pointer'),
    (r'for\s*\([^;()]*:\s*[^;()]*\)\s*[{\w]', 'range-for'),
    (r'\[\s*[&=]?\s*\]\s*\(', 'lambda'),
]


def check_authenticity():
    n = 0
    for p, rel, path in all_code_files():
        raw = rd(path)
        code = strip_comments_and_strings(raw)
        for pat, label in FORBID_TOKENS:
            if pat.startswith(r'\b\w+_s'):
                # allow identifiers that are not CRT secure functions
                for m in re.finditer(pat, code):
                    nm = m.group(0)
                    if re.match(r'\b(strcpy_s|sprintf_s|strcat_s|memcpy_s|fopen_s|_stprintf_s|_tcscpy_s)\b', nm):
                        err(6, '%s/%s: forbidden %s' % (p['name'], rel, nm))
                continue
            if re.search(pat, code):
                err(6, '%s/%s: forbidden construct: %s' % (p['name'], rel, label))
        for m in re.finditer(r'#\s*include\s+<(strsafe\.h|atlimage\.h|afxribbonbar\.h|afxcontrolbars\.h)>', raw):
            err(6, '%s/%s: post-2001 header %s' % (p['name'], rel, m.group(1)))
        # for-scope bug: same 'for (int i' twice in one file at the same function is risky; flag within 60 lines
        lines = code.split('\n')
        last = {}
        for idx, ln in enumerate(lines):
            mm = re.search(r'\bfor\s*\(\s*(?:int|UINT|DWORD|long)\s+(\w+)\s*=', ln)
            if mm:
                v = mm.group(1)
                err(6, '%s/%s:%d: declare loop variable "%s" before the for (VC6 for-scope rule)' % (p['name'], rel, idx + 1, v))
        n += 1
    counts[6] = n


# ---------------------------------------------------------------- check 7
PLACEHOLDER = re.compile(r'\b(TODO|FIXME|XXX|TBD|not implemented|NotImplemented|placeholder|stub)\b', re.I)


def check_placeholders():
    n = 0
    for p, rel, path in all_code_files():
        txt = rd(path)
        for i, ln in enumerate(txt.split('\n')):
            if PLACEHOLDER.search(ln):
                err(7, '%s/%s:%d: placeholder wording: %s' % (p['name'], rel, i + 1, ln.strip()[:60]))
        code = strip_comments_and_strings(txt)
        for m in re.finditer(r'\bvoid\s+\w+::On\w+\s*\([^)]*\)\s*\{\s*\}', code):
            err(7, '%s/%s: empty handler body: %s' % (p['name'], rel, m.group(0)[:50]))
        n += 1
    counts[7] = n


# ---------------------------------------------------------------- check 8
def check_syntax():
    n = 0
    for p in PROJECTS:
        for rel in scan_files(p):
            path = os.path.join(project_dir(p), rel.replace('/', os.sep))
            raw = open(path, 'rb').read()
            if rel.lower().endswith(('.cpp', '.h')):
                txt = raw.decode('latin-1')
                code = strip_comments_and_strings(txt)
                for a, b in (('{', '}'), ('(', ')'), ('[', ']')):
                    if code.count(a) != code.count(b):
                        err(8, '%s/%s: unbalanced %s%s (%d vs %d)' % (p['name'], rel, a, b, code.count(a), code.count(b)))
                if not raw.endswith(b'\n'):
                    err(8, '%s/%s: file does not end with newline' % (p['name'], rel))
                if any(ord(c) > 127 for c in txt):
                    err(8, '%s/%s: non-ASCII character' % (p['name'], rel))
                n += 1
            if rel.lower().endswith(('.rc', '.dsp')):
                if b'\r\n' not in raw or re.search(rb'[^\r]\n', raw):
                    err(8, '%s/%s: must use CRLF line endings' % (p['name'], rel))
    counts[8] = n


# ---------------------------------------------------------------- check 9
def check_seed():
    sd = os.path.join(ROOT, 'database', 'seed')
    minimum = {'CUSTOMER': 150, 'SUPPLIER': 25, 'PRODUCT': 600, 'APP_USER': 12, 'WAREHOUSE': 4, 'BIN_LOCATION': 40,
               'PRODUCT_CATEGORY': 40, 'SALES_ORDER': 400, 'PURCHASE_ORDER': 60, 'INVOICE': 300, 'PAYMENT': 200,
               'FISCAL_PERIOD': 12, 'PRICE_LIST': 5, 'PRICE_LIST_ITEM': 3000, 'DISCOUNT_RULE': 30,
               'EDI_MESSAGE': 20, 'JOB_SCHEDULE': 6, 'AUDIT_LOG': 100, 'SYSTEM_PARAMETER': 20}
    if not os.path.isdir(sd) or not os.listdir(sd):
        (err if FINAL else warn)(9, 'seed CSVs missing (run tools/generate_seed_data.py)')
        return
    tables = {}
    for f in os.listdir(sd):
        if f.lower().endswith('.csv'):
            lines = [l for l in open(os.path.join(sd, f)).read().split('\n') if l.strip()]
            tables[f[:-4].upper()] = lines
    for t, mn in minimum.items():
        have = len(tables.get(t, [])) - 1
        if have < mn:
            err(9, 'seed %s has %d rows (< %d)' % (t, have, mn))
    counts[9] = len(tables)
    # FK integrity (id based) via fk map written by the generator
    fk = os.path.join(ROOT, 'database', 'seed', 'fk_map.txt')
    if os.path.exists(fk):
        for line in open(fk).read().split('\n'):
            line = line.strip()
            if not line or line.startswith('#'):
                continue
            child, col, parent = line.split()
            ct = tables.get(child)
            pt = tables.get(parent)
            if not ct or not pt:
                continue
            ch = ct[0].split(',')
            ph = pt[0].split(',')
            ci = ch.index(col)
            pids = set(l.split(',')[0] for l in pt[1:])
            import csv
            rows = list(csv.reader(ct[1:]))
            for r in rows:
                if len(r) > ci and r[ci] != '' and r[ci] not in pids:
                    err(9, 'FK %s.%s=%s not in %s' % (child, col, r[ci], parent))
                    break


# ---------------------------------------------------------------- check 10
def check_docs():
    need = ['README.md', 'docs/build-progress.md']
    final_need = ['docs/architecture.md', 'docs/module-catalog.md', 'docs/data-dictionary.md', 'docs/messaging.md',
                  'docs/memory-ownership.md', 'docs/known-limitations.md', 'docs/test-plan.md', 'docs/test-results.md',
                  'docs/reports/tech-stack-report.html', 'docs/reports/project-summary.html']
    for f in need:
        if not os.path.exists(os.path.join(ROOT, f)):
            err(10, 'missing %s' % f)
    for f in final_need:
        if not os.path.exists(os.path.join(ROOT, f)):
            (err if FINAL else warn)(10, 'missing %s' % f)


# ---------------------------------------------------------------- check 11
def check_metrics():
    msgmaps = 0
    entries = 0
    for p, rel, path in all_code_files():
        t = rd(path)
        msgmaps += len(re.findall(r'^\s*BEGIN_MESSAGE_MAP', t, re.M))
        entries += len(re.findall(r'^\s*ON_[A-Z_]+\(', t, re.M))
    counts[11] = '%d maps / %d entries' % (msgmaps, entries)
    if msgmaps < 80:
        (err if FINAL else warn)(11, 'BEGIN_MESSAGE_MAP blocks %d (floor 80)' % msgmaps)
    if entries < 500:
        (err if FINAL else warn)(11, 'message-map entries %d (floor 500)' % entries)


# ---------------------------------------------------------------- check 3 (resources)
def check_resources():
    n = 0
    for p in PROJECTS:
        d = project_dir(p)
        rh = os.path.join(d, 'resource.h')
        if not os.path.exists(rh):
            continue
        defs = {}
        vals = {}
        for m in re.finditer(r'^#define\s+(ID\w+|HID\w+)\s+(\d+)', rd(rh), re.M):
            defs[m.group(1)] = int(m.group(2))
        nxt = {}
        for m in re.finditer(r'^#define\s+(_APS_NEXT_\w+)\s+(\d+)', rd(rh), re.M):
            nxt[m.group(1)] = int(m.group(2))
        # duplicates inside namespaces
        ns = {}
        for k, v in defs.items():
            pre = k.split('_')[0]
            kind = 'cmd' if pre == 'ID' else pre
            ns.setdefault((kind if kind != 'IDC' else 'IDC'), {}).setdefault(v, []).append(k)
        for kind, m in ns.items():
            for v, names in m.items():
                if len(names) > 1 and kind in ('IDC', 'cmd'):
                    err(3, '%s/resource.h: duplicate value %d for %s' % (p['name'], v, ','.join(names)))
        if nxt:
            if nxt.get('_APS_NEXT_COMMAND_VALUE', 0) <= max([v for k, v in defs.items() if k.startswith('ID_')] + [0]):
                err(3, '%s/resource.h: _APS_NEXT_COMMAND_VALUE too low' % p['name'])
            if nxt.get('_APS_NEXT_CONTROL_VALUE', 0) <= max([v for k, v in defs.items() if k.startswith('IDC_')] + [0]):
                err(3, '%s/resource.h: _APS_NEXT_CONTROL_VALUE too low' % p['name'])
        used = set()
        for rel in scan_files(p):
            path = os.path.join(d, rel.replace('/', os.sep))
            if rel.lower().endswith(('.cpp', '.h', '.rc')) and rel.lower() != 'resource.h':
                t = rd(path)
                code = strip_comments_and_strings(t) if rel.lower().endswith(('.cpp', '.h')) else t
                for m in re.finditer(r'\b(ID[DCSRBIM]_\w+|ID_\w+)\b', code):
                    used.add((m.group(1), rel))
        for name, rel in sorted(used):
            if name not in defs and not name.startswith(('ID_FILE_', 'ID_EDIT_', 'ID_VIEW_', 'ID_APP_', 'ID_WINDOW_',
                                                         'ID_HELP', 'ID_INDICATOR_', 'ID_NEXT_PANE', 'ID_PREV_PANE',
                                                         'IDOK', 'IDCANCEL', 'ID_CONTEXT_HELP', 'ID_DEFAULT_HELP', 'ID_SEPARATOR',
                                                         'IDC_STATIC', 'IDC_ARROW', 'IDC_WAIT', 'IDC_HAND', 'IDC_IBEAM',
                                                         'IDI_APPLICATION', 'IDD_PROPPAGE', 'IDR_FRAME')):
                err(3, '%s/%s: undefined resource ID %s' % (p['name'], rel, name))
        n += len(defs)
    counts[3] = n


def main():
    checks = [(1, 'Project completeness', check_projects), (2, 'Includes & guards', check_includes),
              (3, 'Resource consistency', check_resources), (4, 'Message maps', check_message_maps),
              (5, 'Layering', check_layering), (6, 'Period authenticity (VC6)', check_authenticity),
              (7, 'Placeholder scan', check_placeholders), (8, 'Syntax sanity', check_syntax),
              (9, 'Seed data', check_seed), (10, 'Docs present', check_docs), (11, 'Metric floors', check_metrics)]
    for num, name, fn in checks:
        fn()
    print('%-4s %-30s %-8s %-8s %s' % ('#', 'Check', 'Errors', 'Warns', 'Scanned'))
    for num, name, fn in checks:
        e = len([1 for c, m in errors if c == num])
        w = len([1 for c, m in warnings if c == num])
        print('%-4d %-30s %-8d %-8d %s' % (num, name, e, w, counts.get(num, '-')))
    for c, m in errors[:80]:
        print('ERROR [%d] %s' % (c, m))
    if len(errors) > 80:
        print('... %d more errors' % (len(errors) - 80))
    for c, m in warnings[:20]:
        print('WARN  [%d] %s' % (c, m))
    print('\nRESULT: %d error(s), %d warning(s)  (%s mode)' % (len(errors), len(warnings), 'FINAL' if FINAL else 'phase'))
    sys.exit(1 if errors else 0)


if __name__ == '__main__':
    main()
