#!/usr/bin/env python
"""Generate compat/vs2022/Meridian.sln + <Project>.vcxproj(.filters) from the .dsp file lists.

The VC6 .dsp files are the single source of truth. Run generate_vc6_projects.py first.
This is a *build convenience profile*: sources are unchanged 2001-dialect C++.
"""
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from projects import PROJECTS, ROOT, guid, by_name

OUT = os.path.join(ROOT, 'compat', 'vs2022')
SLN_TYPE = '8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942'


def write(path, text):
    data = text.replace('\r\n', '\n').replace('\n', '\r\n')
    f = open(path, 'wb')
    f.write(data.encode('utf-8'))
    f.close()


def dsp_files(p):
    path = os.path.join(ROOT, p['name'], p['name'] + '.dsp')
    if not os.path.exists(path):
        raise SystemExit('missing %s - run generate_vc6_projects.py first' % path)
    out = []
    for line in open(path).read().splitlines():
        m = re.match(r'SOURCE=\.\\(.+)$', line.strip())
        if m:
            out.append(m.group(1))
    return out


def vcxproj(p):
    files = dsp_files(p)
    cc = [f for f in files if f.lower().endswith('.cpp')]
    ci = [f for f in files if f.lower().endswith('.h')]
    rc = [f for f in files if f.lower().endswith('.rc')]
    img = [f for f in files if f.lower().endswith(('.ico', '.bmp', '.cur'))]
    defs = [f for f in files if f.lower().endswith('.def')]
    ctype = {'dll': 'DynamicLibrary'}.get(p['kind'], 'Application')
    sub = 'Windows' if p['kind'] in ('dll', 'exe') else 'Console'
    L = ['<?xml version="1.0" encoding="utf-8"?>',
         '<Project DefaultTargets="Build" ToolsVersion="17.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">',
         '  <ItemGroup Label="ProjectConfigurations">']
    for cfg in ('Debug', 'Release'):
        L += ['    <ProjectConfiguration Include="%s|Win32">' % cfg,
              '      <Configuration>%s</Configuration>' % cfg,
              '      <Platform>Win32</Platform>',
              '    </ProjectConfiguration>']
    L.append('  </ItemGroup>')
    L += ['  <PropertyGroup Label="Globals">',
          '    <ProjectGuid>{%s}</ProjectGuid>' % guid(p['name']),
          '    <RootNamespace>%s</RootNamespace>' % p['name'],
          '    <Keyword>MFCProj</Keyword>',
          '    <WindowsTargetPlatformVersion>10.0</WindowsTargetPlatformVersion>',
          '  </PropertyGroup>',
          '  <Import Project="$(VCTargetsPath)\\Microsoft.Cpp.Default.props" />']
    for cfg in ('Debug', 'Release'):
        L += ['  <PropertyGroup Condition="\'$(Configuration)|$(Platform)\'==\'%s|Win32\'" Label="Configuration">' % cfg,
              '    <ConfigurationType>%s</ConfigurationType>' % ctype,
              '    <UseDebugLibraries>%s</UseDebugLibraries>' % ('true' if cfg == 'Debug' else 'false'),
              '    <PlatformToolset>v143</PlatformToolset>',
              '    <UseOfMfc>Dynamic</UseOfMfc>',
              '    <CharacterSet>MultiByte</CharacterSet>',
              '  </PropertyGroup>']
    L += ['  <Import Project="$(VCTargetsPath)\\Microsoft.Cpp.props" />',
          '  <PropertyGroup>',
          '    <OutDir>$(SolutionDir)bin\\$(Configuration)\\</OutDir>',
          '    <IntDir>$(SolutionDir)obj\\$(ProjectName)\\$(Configuration)\\</IntDir>',
          '    <TargetName>%s</TargetName>' % p['output'],
          '  </PropertyGroup>']
    d = ['WIN32', '_MBCS', '_AFXDLL', 'WINVER=0x0601', '_WIN32_WINNT=0x0601', '_CRT_SECURE_NO_WARNINGS',
         '_CRT_NONSTDC_NO_DEPRECATE', '_AFX_SECURE_NO_WARNINGS', 'MDMS_COMPAT_BUILD', 'MDMS_BUILD_' + p['name'].upper()]
    d += p['defs']
    if p['kind'] in ('console', 'service'):
        d.append('_CONSOLE')
    else:
        d.append('_WINDOWS')
    for cfg in ('Debug', 'Release'):
        dd = d + (['_DEBUG'] if cfg == 'Debug' else ['NDEBUG'])
        L += ['  <ItemDefinitionGroup Condition="\'$(Configuration)|$(Platform)\'==\'%s|Win32\'">' % cfg,
              '    <ClCompile>',
              '      <WarningLevel>Level3</WarningLevel>',
              '      <PreprocessorDefinitions>%s;%%(PreprocessorDefinitions)</PreprocessorDefinitions>' % ';'.join(dd),
              '      <AdditionalIncludeDirectories>$(ProjectDir)..\\..\\%s;$(ProjectDir)..\\..;%%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories>' % p['name'],
              '      <PrecompiledHeader>Use</PrecompiledHeader>',
              '      <PrecompiledHeaderFile>stdafx.h</PrecompiledHeaderFile>',
              '      <ConformanceMode>false</ConformanceMode>',
              '      <PermissiveConformance>false</PermissiveConformance>' if False else '      <MultiProcessorCompilation>true</MultiProcessorCompilation>',
              '      <Optimization>%s</Optimization>' % ('Disabled' if cfg == 'Debug' else 'MaxSpeed'),
              '    </ClCompile>',
              '    <ResourceCompile>',
              '      <PreprocessorDefinitions>%s;%%(PreprocessorDefinitions)</PreprocessorDefinitions>' % ('_DEBUG' if cfg == 'Debug' else 'NDEBUG'),
              '      <AdditionalIncludeDirectories>$(ProjectDir)..\\..\\%s;%%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories>' % p['name'],
              '    </ResourceCompile>',
              '    <Link>',
              '      <SubSystem>%s</SubSystem>' % sub,
              '      <GenerateDebugInformation>true</GenerateDebugInformation>',
              '      <AdditionalDependencies>%s%%(AdditionalDependencies)</AdditionalDependencies>' % ''.join(x + ';' for x in p['libs']),
              ]
        if defs:
            L.append('      <ModuleDefinitionFile>$(ProjectDir)..\\..\\%s\\%s</ModuleDefinitionFile>' % (p['name'], defs[0]))
        L += ['    </Link>', '  </ItemDefinitionGroup>']
    base = '..\\..\\%s\\' % p['name']
    L.append('  <ItemGroup>')
    for f in cc:
        if f.lower() == 'stdafx.cpp':
            L += ['    <ClCompile Include="%s%s">' % (base, f), '      <PrecompiledHeader>Create</PrecompiledHeader>', '    </ClCompile>']
        else:
            L.append('    <ClCompile Include="%s%s" />' % (base, f))
    L.append('  </ItemGroup>')
    L.append('  <ItemGroup>')
    for f in ci:
        L.append('    <ClInclude Include="%s%s" />' % (base, f))
    L.append('  </ItemGroup>')
    if rc:
        L.append('  <ItemGroup>')
        for f in rc:
            L.append('    <ResourceCompile Include="%s%s" />' % (base, f))
        L.append('  </ItemGroup>')
    if img:
        L.append('  <ItemGroup>')
        for f in img:
            tag = 'Image' if f.lower().endswith(('.ico', '.bmp', '.cur')) else 'None'
            L.append('    <%s Include="%s%s" />' % (tag, base, f))
        L.append('  </ItemGroup>')
    if p['deps']:
        L.append('  <ItemGroup>')
        for dname in p['deps']:
            L += ['    <ProjectReference Include="%s.vcxproj">' % dname,
                  '      <Project>{%s}</Project>' % guid(dname),
                  '    </ProjectReference>']
        L.append('  </ItemGroup>')
    L += ['  <Import Project="$(VCTargetsPath)\\Microsoft.Cpp.targets" />', '</Project>']
    return '\n'.join(L) + '\n', cc + ci + rc + img + defs


def filters(p, files):
    L = ['<?xml version="1.0" encoding="utf-8"?>',
         '<Project ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">']
    folders = set()
    for f in files:
        parts = f.replace('\\', '/').split('/')[:-1]
        for i in range(1, len(parts) + 1):
            folders.add('\\'.join(parts[:i]))
    L.append('  <ItemGroup>')
    for fo in sorted(folders):
        L += ['    <Filter Include="%s">' % fo, '      <UniqueIdentifier>{%s}</UniqueIdentifier>' % guid(p['name'] + fo), '    </Filter>']
    L.append('  </ItemGroup>')
    L.append('  <ItemGroup>')
    base = '..\\..\\%s\\' % p['name']
    for f in files:
        ext = f.lower().rsplit('.', 1)[-1]
        tag = {'cpp': 'ClCompile', 'h': 'ClInclude', 'rc': 'ResourceCompile'}.get(ext, 'Image' if ext in ('ico', 'bmp', 'cur') else 'None')
        parts = f.replace('/', '\\').split('\\')[:-1]
        if parts:
            L += ['    <%s Include="%s%s">' % (tag, base, f), '      <Filter>%s</Filter>' % '\\'.join(parts), '    </%s>' % tag]
        else:
            L.append('    <%s Include="%s%s" />' % (tag, base, f))
    L += ['  </ItemGroup>', '</Project>']
    return '\n'.join(L) + '\n'


def sln():
    L = ['', 'Microsoft Visual Studio Solution File, Format Version 12.00', '# Visual Studio Version 17',
         'VisualStudioVersion = 17.0.31903.59', 'MinimumVisualStudioVersion = 10.0.40219.1']
    for p in PROJECTS:
        L.append('Project("{%s}") = "%s", "%s.vcxproj", "{%s}"' % (SLN_TYPE, p['name'], p['name'], guid(p['name'])))
        if p['deps']:
            L.append('\tProjectSection(ProjectDependencies) = postProject')
            for d in p['deps']:
                L.append('\t\t{%s} = {%s}' % (guid(d), guid(d)))
            L.append('\tEndProjectSection')
        L.append('EndProject')
    L += ['Global', '\tGlobalSection(SolutionConfigurationPlatforms) = preSolution',
          '\t\tDebug|Win32 = Debug|Win32', '\t\tRelease|Win32 = Release|Win32', '\tEndGlobalSection',
          '\tGlobalSection(ProjectConfigurationPlatforms) = postSolution']
    for p in PROJECTS:
        g = guid(p['name'])
        for cfg in ('Debug', 'Release'):
            L.append('\t\t{%s}.%s|Win32.ActiveCfg = %s|Win32' % (g, cfg, cfg))
            L.append('\t\t{%s}.%s|Win32.Build.0 = %s|Win32' % (g, cfg, cfg))
    L += ['\tEndGlobalSection', '\tGlobalSection(SolutionProperties) = preSolution', '\t\tHideSolutionNode = FALSE',
          '\tEndGlobalSection', 'EndGlobal']
    return '\n'.join(L) + '\n'


def main():
    if not os.path.isdir(OUT):
        os.makedirs(OUT)
    for p in PROJECTS:
        text, files = vcxproj(p)
        write(os.path.join(OUT, p['name'] + '.vcxproj'), text)
        write(os.path.join(OUT, p['name'] + '.vcxproj.filters'), filters(p, files))
        print('wrote %s.vcxproj (%d items)' % (p['name'], len(files)))
    write(os.path.join(OUT, 'Meridian.sln'), sln())
    print('wrote Meridian.sln')


if __name__ == '__main__':
    main()
