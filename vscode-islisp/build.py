"""Build a universal VSIX using only Python 3."""
import json
from pathlib import Path
from xml.etree import ElementTree as ET
from zipfile import ZipFile, ZIP_DEFLATED

root = Path(__file__).resolve().parent
p = json.loads((root / 'package.json').read_text())
manifest = ET.Element('PackageManifest', Version='2.0.0', xmlns='http://schemas.microsoft.com/developer/vsx-schema/2011')
add = ET.SubElement
meta = add(manifest, 'Metadata')
add(meta, 'Identity', Language='en-US', Id=p['name'], Version=p['version'], Publisher=p['publisher'])
add(meta, 'DisplayName').text = p['displayName']
add(meta, 'Description').text = p['description']
add(meta, 'Categories').text = ','.join(p['categories'])
add(meta, 'Tags').text = ','.join(p['keywords'])
add(meta, 'License').text = 'extension/LICENSE'
props = add(meta, 'Properties')
add(props, 'Property', Id='Microsoft.VisualStudio.Code.Engine', Value=p['engines']['vscode'])
add(add(manifest, 'Installation'), 'InstallationTarget', Id='Microsoft.VisualStudio.Code')
add(manifest, 'Dependencies')
assets = add(manifest, 'Assets')
for kind, file in [('Code.Manifest', 'package.json'), ('Services.Content.Details', 'README.md'),
                   ('Services.Content.License', 'LICENSE')]:
    add(assets, 'Asset', Type='Microsoft.VisualStudio.' + kind, Path='extension/' + file, Addressable='true')
types = ET.Element('Types', xmlns='http://schemas.openxmlformats.org/package/2006/content-types')
for ext, mime in [('json','application/json'), ('js','application/javascript'), ('md','text/markdown'),
                  ('vsixmanifest','text/xml')]:
    add(types, 'Default', Extension=ext, ContentType=mime)
add(types, 'Override', PartName='/extension/LICENSE', ContentType='text/plain')
with ZipFile(root / "{name}-{version}.vsix".format(**p), 'w', ZIP_DEFLATED) as archive:
    archive.writestr('[Content_Types].xml', ET.tostring(types))
    archive.writestr('extension.vsixmanifest', ET.tostring(manifest))
    for file in ['package.json','README.md','LICENSE','extension.js','islisp.tmLanguage.json','language-configuration.json']:
        archive.write(root / file, 'extension/' + file)
