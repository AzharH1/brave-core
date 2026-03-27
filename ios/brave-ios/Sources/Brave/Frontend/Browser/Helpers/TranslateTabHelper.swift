// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import BraveCore
@_spi(ChromiumWebViewAccess) import Web

extension TabDataValues {
  private struct TranslateTabHelperKey: TabDataKey {
    static var defaultValue: TranslateTabHelper?
  }

  var translate: TranslateTabHelper? {
    get { self[TranslateTabHelperKey.self] }
    set { self[TranslateTabHelperKey.self] = newValue }
  }
}

class TranslateTabHelper: TabObserver {
  private weak var tab: (any TabState)?
  private let delegate: TranslationControllerDelegate = .init()

  init(tab: some TabState) {
    self.tab = tab
    tab.addObserver(self)
  }

  deinit {
    tab?.removeObserver(self)
  }

  // MARK: - TabObserver

  func tabDidCreateWebView(_ tab: some TabState) {
    guard let webView = BraveWebView.from(tab: tab) else { return }
    webView.translationController.delegate = delegate
  }

  func tabWillBeDestroyed(_ tab: some TabState) {
    tab.removeObserver(self)
  }

  private class TranslationControllerDelegate: NSObject, CWVTranslationControllerDelegate {
    func translationController(
      _ controller: CWVTranslationController,
      canOfferTranslationFrom pageLanguage: CWVTranslationLanguage,
      to userLanguage: CWVTranslationLanguage
    ) {
      print("can offer translate from \(pageLanguage.localizedName) to \(userLanguage.localizedName)")
      controller.translatePage(from: pageLanguage, to: userLanguage, userInitiated: false)
    }
  }
}
