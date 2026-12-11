#!/usr/bin/env python
"""Shared project metadata for the Meridian DMS workspace (tooling only, not part of the app).

Single source of truth for: project names, kinds, dependencies, libraries, defines.
Used by generate_vc6_projects.py, generate_compat_projects.py and verify_project.py.
"""
import os
import uuid

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))

# kind: dll (MFC extension DLL), exe (GUI), console (MFC core, console subsystem), service
PROJECTS = [
    dict(name='MdmsCommon', kind='dll', output='MdmsCommon', deps=[],
         libs=['advapi32.lib', 'oleaut32.lib'], defs=['_AFXEXT', '_WINDLL'], layer='common'),
    dict(name='MdmsData', kind='dll', output='MdmsData', deps=['MdmsCommon'],
         libs=['odbc32.lib', 'odbccp32.lib'], defs=['_AFXEXT', '_WINDLL'], layer='data'),
    dict(name='MdmsBusiness', kind='dll', output='MdmsBusiness', deps=['MdmsData', 'MdmsCommon'],
         libs=['advapi32.lib', 'shlwapi.lib'], defs=['_AFXEXT', '_WINDLL'], layer='business'),
    dict(name='MdmsClient', kind='exe', output='MeridianDMS', deps=['MdmsBusiness', 'MdmsData', 'MdmsCommon'],
         libs=['version.lib', 'winmm.lib', 'shlwapi.lib', 'comctl32.lib'], defs=[], layer='ui'),
    dict(name='MdmsPriceBook', kind='exe', output='MdmsPriceBook', deps=['MdmsCommon'],
         libs=['version.lib', 'shlwapi.lib', 'comctl32.lib'], defs=[], layer='ui'),
    dict(name='MdmsAdmin', kind='exe', output='MdmsAdmin', deps=['MdmsBusiness', 'MdmsData', 'MdmsCommon'],
         libs=['version.lib', 'shlwapi.lib', 'comctl32.lib', 'odbccp32.lib', 'advapi32.lib'], defs=[], layer='ui'),
    dict(name='MdmsService', kind='service', output='MdmsSched', deps=['MdmsBusiness', 'MdmsData', 'MdmsCommon'],
         libs=['advapi32.lib'], defs=[], layer='service'),
    dict(name='MdmsTests', kind='console', output='MdmsTests', deps=['MdmsBusiness', 'MdmsData', 'MdmsCommon'],
         libs=['advapi32.lib'], defs=[], layer='tests'),
]

SOURCE_EXTS = ('.cpp', '.h')
RESOURCE_EXTS = ('.rc', '.rc2', '.ico', '.bmp', '.cur', '.def')
ALL_EXTS = SOURCE_EXTS + RESOURCE_EXTS
SKIP_DIRS = ('bin', 'obj', 'Debug', 'Release', '.vs')


def guid(name):
    return str(uuid.uuid5(uuid.NAMESPACE_DNS, name + '.meridian.example.test')).upper()


def project_dir(p):
    return os.path.join(ROOT, p['name'])


def scan_files(p):
    """Return sorted list of project-relative paths (forward slashes) for all buildable files."""
    out = []
    base = project_dir(p)
    for dp, dn, fn in os.walk(base):
        dn[:] = [d for d in dn if d not in SKIP_DIRS]
        for f in fn:
            if f.lower().endswith(ALL_EXTS):
                rel = os.path.relpath(os.path.join(dp, f), base).replace(os.sep, '/')
                out.append(rel)
    return sorted(out, key=lambda s: s.lower())


def by_name(name):
    for p in PROJECTS:
        if p['name'] == name:
            return p
    raise KeyError(name)
