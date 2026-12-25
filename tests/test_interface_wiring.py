import unittest
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def read(f):return (ROOT/f).read_text(encoding='utf-8')
class InterfaceWiringTests(unittest.TestCase):
 def test_language_picker_uses_project_popup_and_embedded_catalogs(self):
  source=read('src/searchable_language_combo.cpp')
  for token in ('Qt::Popup','m_filter->setPlaceholderText','void SearchableLanguageCombo::filterItems(',
                'm_popup->show()','setCurrentIndex(index)'):
   self.assertIn(token,source)
  self.assertIn('m_language=new SearchableLanguageCombo(',read('src/main_window.cpp'))
  self.assertIn('OriginLanguages::available(',read('src/main_window.cpp'))
  self.assertIn('filterKeys=QStringList()',read('src/driver_workspace.cpp'))
  self.assertIn('Sidebar::applyOriginLanguage(',read('src/sidebar.cpp'))
 def test_win32_popup_rounded_with_alpha_and_paint(self):
  pop=read('src/premium_popover.cpp')
  for token in ('setAttribute(Qt::WA_TranslucentBackground,true)', 'drawRoundedRect(', 'Qt::NoDropShadowWindowHint','popupColor(m_dark)'):
   self.assertIn(token,pop)
  self.assertNotIn('setMask(QRegion(',pop)
  self.assertIn('m_installPopup->setDark(dark)',read('src/driver_workspace.cpp'))
 def test_metrics_and_controls_have_separate_rows(self):
  ui=read('src/driver_workspace.cpp')
  self.assertIn('choices->addWidget(m_viewOptions,0,Qt::AlignTop);choices->addWidget(m_installOptions,0,Qt::AlignTop)',ui)
  self.assertIn('heading->addWidget(m_all,0,Qt::AlignVCenter);heading->addWidget(m_scan,0,Qt::AlignVCenter)',ui)
  self.assertIn('barLine->addWidget(m_none);',ui)
  self.assertIn('barLine->addWidget(m_install);',ui)
 def test_build_entry_point_requires_static_dependencies_and_does_not_autolaunch(self):
  source=read('tools/build.ps1')
  self.assertIn('bootstrap_fonts.py',source)
  self.assertIn('-SingleFile -NoLaunch',source)
  self.assertIn('build_native_engine.ps1',source)
  self.assertIn('tools\\build.ps1',read('BUILD.cmd'))
  self.assertIn('VERSION.txt',read('tools/integration/build_native_engine.ps1'))
  self.assertIn('$expectedVersion',read('tools/integration/build_native_engine.ps1'))
 def test_no_false_claim_real_install_or_rename_origin(self):
  self.assertIn('SDIO_MODERN_ENABLE_EXPERIMENTAL_INSTALL',read('src/engine_bridge.cpp'))
  self.assertIn('Matching-only builds cannot modify Windows drivers',read('src/installation_workspace.cpp'))
  self.assertIn('Snappy Driver Installer',read('src/title_bar.cpp'))
  self.assertNotIn('R17 UI UPDATE',read('src/title_bar.cpp'))
  version=read('VERSION.txt').strip().replace('.',',')+',0'
  self.assertIn('FILEVERSION '+version,read('resources.rc'))
  plain=read('VERSION.txt').strip()
  self.assertIn('#define SDIO_APP_VERSION "'+plain+'"',read('src/app_version.h'))
  self.assertIn('version="'+plain+'.0"',read('app.manifest'))
  for unit in ('src/main.cpp','src/app_update.cpp','src/support_report.cpp','i18n/arabic.json','i18n/english.json'):
   self.assertNotIn(plain,read(unit),unit+' must use SDIO_APP_VERSION')
  self.assertIn('UI © 2026 Tarek Sadek',read('src/sidebar.cpp'))
 def test_build_files_include_new_picker_and_cpp_is_not_faked(self):
  for unit in ('src/searchable_language_combo.cpp','src/searchable_language_combo.h'):
   self.assertTrue((ROOT/unit).exists())
   self.assertIn(unit,read('SDIO_Modern_Qt.pro'))
  self.assertIn('src/searchable_language_combo.cpp',read('CMakeLists.txt'))
  self.assertIn('Script script;script.initEngine(paths.forceReindex?L"reindex":L"")',read('native/origin_native.cpp'))
 def test_ui_speed_deferred_expensive_diagnostics(self):
  self.assertIn('QTimer::singleShot(m_openingActive?2300:250,this,[this](){if(!m_engine->isBusy())updateDiagnostics();});',read('src/main_window.cpp'))
  self.assertIn('Origin scan: %1 ms; Qt list: %2 ms',read('src/main_window.cpp'))
  self.assertIn('bool hasRecommended=false;',read('native/origin_native.cpp'))
  self.assertIn('if(c.recommended)hasRecommended=true;',read('native/origin_native.cpp'))
  self.assertIn('QRegularExpressionMatchIterator match=regex.globalMatch(source);',read('src/origin_languages.cpp'))
if __name__=='__main__':unittest.main()
