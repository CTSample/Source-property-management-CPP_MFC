#!/usr/bin/env python
"""Generate Meridian.dsw and one .dsp per project (Visual C++ 6.0 format, CRLF, ASCII).

The .dsp files are the single source of truth for file lists; the compat generator reads them.
Re-run after adding or removing any source file:  python tools/generate_vc6_projects.py
"""
import os
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from projects import PROJECTS, ROOT, project_dir, scan_files, by_name

TARGTYPE = {
    'dll': ('Win32 (x86) Dynamic-Link Library', '0x0102'),
    'exe': ('Win32 (x86) Application', '0x0101'),
    'service': ('Win32 (x86) Application', '0x0101'),
    'console': ('Win32 (x86) Console Application', '0x0103'),
}


def write(path, text):
    data = text.replace('\r\n', '\n').replace('\n', '\r\n')
    f = open(path, 'wb')
    f.write(data.encode('ascii'))
    f.close()


def cpp_flags(p, debug):
    d = ['WIN32', '_WINDOWS', '_MBCS', '_AFXDLL']
    d += ['_DEBUG'] if debug else ['NDEBUG']
    if p['kind'] == 'console' or p['kind'] == 'service':
        d = [x for x in d if x != '_WINDOWS'] + ['_CONSOLE']
    d += p['defs']
    d += ['MDMS_BUILD_' + p['name'].upper()]
    flags = '/nologo /%s /W3 /GX ' % ('MDd' if debug else 'MD')
    flags += '/Gm /ZI /Od ' if debug else '/O2 '
    flags += '/I "." /I ".." '
    flags += ' '.join('/D "%s"' % x for x in d)
    flags += ' /Yu"stdafx.h" /FD /c' if True else ''
    return flags


def link_flags(p, debug):
    cfg = 'Debug' if debug else 'Release'
    libs = list(p['libs'])
    for dep in p['deps']:
        libs.append('..\\bin\\%s\\%s.lib' % (cfg, by_name(dep)['output']))
    sub = {'dll': 'windows /dll', 'exe': 'windows', 'service': 'console', 'console': 'console'}[p['kind']]
    s = '/nologo /subsystem:%s' % sub
    if debug:
        s += ' /debug /pdbtype:sept'
    s += ' /machine:I386'
    if debug:
        s += ' /out:"..\\bin\\Debug\\%s%s"' % (p['output'], '.dll' if p['kind'] == 'dll' else '.exe')
        if p['kind'] == 'dll':
            s += ' /implib:"..\\bin\\Debug\\%s.lib"' % p['output']
    else:
        s += ' /out:"..\\bin\\Release\\%s%s"' % (p['output'], '.dll' if p['kind'] == 'dll' else '.exe')
        if p['kind'] == 'dll':
            s += ' /implib:"..\\bin\\Release\\%s.lib"' % p['output']
    return s + ' ' + ' '.join(libs)


def config_block(p, debug):
    cfg = 'Debug' if debug else 'Release'
    name = '%s - Win32 %s' % (p['name'], cfg)
    L = []
    L.append('# PROP BASE Use_MFC 6')
    L.append('# PROP BASE Use_Debug_Libraries %d' % (1 if debug else 0))
    L.append('# PROP BASE Output_Dir "%s"' % cfg)
    L.append('# PROP BASE Intermediate_Dir "%s"' % cfg)
    L.append('# PROP BASE Target_Dir ""')
    L.append('# PROP Use_MFC 6')
    L.append('# PROP Use_Debug_Libraries %d' % (1 if debug else 0))
    L.append('# PROP Output_Dir "..\\bin\\%s"' % cfg)
    L.append('# PROP Intermediate_Dir "..\\obj\\%s\\%s"' % (p['name'], cfg))
    L.append('# PROP Ignore_Export_Lib 0')
    L.append('# PROP Target_Dir ""')
    L.append('# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "_MBCS" /YX /FD /c')
    L.append('# ADD CPP ' + cpp_flags(p, debug))
    L.append('# ADD BASE MTL /nologo /D "%s" /mktyplib203 /win32' % ('_DEBUG' if debug else 'NDEBUG'))
    L.append('# ADD MTL /nologo /D "%s" /mktyplib203 /win32' % ('_DEBUG' if debug else 'NDEBUG'))
    L.append('# ADD BASE RSC /l 0x409 /d "%s"' % ('_DEBUG' if debug else 'NDEBUG'))
    L.append('# ADD RSC /l 0x409 /d "%s" /d "_AFXDLL"' % ('_DEBUG' if debug else 'NDEBUG'))
    L.append('BSC32=bscmake.exe')
    L.append('# ADD BASE BSC32 /nologo')
    L.append('# ADD BSC32 /nologo')
    L.append('LINK32=link.exe')
    L.append('# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386')
    L.append('# ADD LINK32 ' + link_flags(p, debug))
    if p['kind'] == 'dll':
        pass
    return L


def dsp_text(p):
    n = p['name']
    tt = TARGTYPE[p['kind']]
    kindname = tt[0]
    L = []
    L.append('# Microsoft Developer Studio Project File - Name="%s" - Package Owner=<4>' % n)
    L.append('# Microsoft Developer Studio Generated Build File, Format Version 6.00')
    L.append('# ** DO NOT EDIT **')
    L.append('')
    L.append('# TARGTYPE "%s" %s' % tt)
    L.append('')
    L.append('CFG=%s - Win32 Debug' % n)
    L.append('!MESSAGE This is not a valid makefile. To build this project using NMAKE,')
    L.append('!MESSAGE use the Export Makefile command and run')
    L.append('!MESSAGE ')
    L.append('!MESSAGE NMAKE /f "%s.mak".' % n)
    L.append('!MESSAGE ')
    L.append('!MESSAGE You can specify a configuration when running NMAKE')
    L.append('!MESSAGE by defining the macro CFG on the command line. For example:')
    L.append('!MESSAGE ')
    L.append('!MESSAGE NMAKE /f "%s.mak" CFG="%s - Win32 Debug"' % (n, n))
    L.append('!MESSAGE ')
    L.append('!MESSAGE Possible choices for configuration are:')
    L.append('!MESSAGE ')
    L.append('!MESSAGE "%s - Win32 Release" (based on "%s")' % (n, kindname))
    L.append('!MESSAGE "%s - Win32 Debug" (based on "%s")' % (n, kindname))
    L.append('!MESSAGE ')
    L.append('')
    L.append('# Begin Project')
    L.append('# PROP AllowPerConfigDependencies 0')
    L.append('# PROP Scc_ProjName ""')
    L.append('# PROP Scc_LocalPath ""')
    L.append('CPP=cl.exe')
    L.append('MTL=midl.exe')
    L.append('RSC=rc.exe')
    L.append('')
    L.append('!IF  "$(CFG)" == "%s - Win32 Release"' % n)
    L.append('')
    L += config_block(p, False)
    L.append('')
    L.append('!ELSEIF  "$(CFG)" == "%s - Win32 Debug"' % n)
    L.append('')
    L += config_block(p, True)
    L.append('')
    L.append('!ENDIF ')
    L.append('')
    L.append('# Begin Target')
    L.append('')
    L.append('# Name "%s - Win32 Release"' % n)
    L.append('# Name "%s - Win32 Debug"' % n)
    files = scan_files(p)
    groups = [
        ('Source Files', 'cpp;c;cxx;rc;def;r;odl;idl;hpj;bat', ('.cpp', '.def')),
        ('Header Files', 'h;hpp;hxx;hm;inl', ('.h',)),
        ('Resource Files', 'ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe', ('.rc', '.rc2', '.ico', '.bmp', '.cur')),
    ]
    for gname, filt, exts in groups:
        sel = [f for f in files if f.lower().endswith(exts)]
        if gname == 'Source Files':
            sel = [f for f in sel if not f.lower().endswith('.rc')] + [f for f in files if f.lower().endswith('.rc')]
        if gname == 'Resource Files':
            sel = [f for f in sel if not f.lower().endswith('.rc')]
        L.append('# Begin Group "%s"' % gname)
        L.append('')
        L.append('# PROP Default_Filter "%s"' % filt)
        for f in sel:
            L.append('# Begin Source File')
            L.append('')
            L.append('SOURCE=.\\%s' % f.replace('/', '\\'))
            if f.lower() == 'stdafx.cpp':
                L.append('# ADD CPP /Yc"stdafx.h"')
            L.append('# End Source File')
        L.append('# End Group')
    L.append('# End Target')
    L.append('# End Project')
    return '\n'.join(L) + '\n'


def dsw_text():
    L = []
    L.append('Microsoft Developer Studio Workspace File, Format Version 6.00')
    L.append('# WARNING: DO NOT EDIT OR DELETE THIS WORKSPACE FILE!')
    L.append('')
    L.append('###############################################################################')
    L.append('')
    for p in PROJECTS:
        L.append('Project: "%s"=.\\%s\\%s.dsp - Package Owner=<4>' % (p['name'], p['name'], p['name']))
        L.append('')
        L.append('Package=<5>')
        L.append('{{{')
        L.append('}}}')
        L.append('')
        L.append('Package=<4>')
        L.append('{{{')
        for d in p['deps']:
            L.append('    Begin Project Dependency')
            L.append('    Project_Dep_Name %s' % d)
            L.append('    End Project Dependency')
        L.append('}}}')
        L.append('')
        L.append('###############################################################################')
        L.append('')
    L.append('Global:')
    L.append('')
    L.append('Package=<5>')
    L.append('{{{')
    L.append('}}}')
    L.append('')
    L.append('Package=<3>')
    L.append('{{{')
    L.append('}}}')
    L.append('')
    L.append('###############################################################################')
    L.append('')
    return '\n'.join(L)


def main():
    for p in PROJECTS:
        if not os.path.isdir(project_dir(p)):
            os.makedirs(project_dir(p))
        write(os.path.join(project_dir(p), p['name'] + '.dsp'), dsp_text(p))
        print('wrote %s.dsp (%d files)' % (p['name'], len(scan_files(p))))
    write(os.path.join(ROOT, 'Meridian.dsw'), dsw_text())
    print('wrote Meridian.dsw')


if __name__ == '__main__':
    main()
