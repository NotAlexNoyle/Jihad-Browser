/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Jihad Browser — GoannaRenderPage implementation. See GoannaRenderPage.h.
 * Consolidates the proven embed_load pipeline (T-019/T-020/T-024) into a class.
 */
#include "GoannaRenderPage.h"
#include "EngineCompat.h"
#include "EngineCalls.h"
#include "EngineHost.h"
#include "DialogService.h"   // jihad::PostNotification — the non-blocking message channel (R5)

// JIHAD_OFFSCREEN_ONLY (device/ARM headless build): the engine's libxul is built
// with MOZ_WIDGET_TOOLKIT=headless (no GTK/X). Compile the daemon GTK-free too so
// the device bundle need not ship libgtk/gdk/pango/cairo/X. Only the JIHAD_OFFSCREEN
// PuppetWidget path is used; the legacy on-screen GTK-window path is compiled out.
#ifdef JIHAD_OFFSCREEN_ONLY
#define JIHAD_GTK_PUMP() ((void)0)
#else
#include <gtk/gtk.h>
#define JIHAD_GTK_PUMP() do { while (gtk_events_pending()) gtk_main_iteration_do(FALSE); } while (0)
#endif
#include <glib.h>
#include <ctime>

#include "nsCOMPtr.h"
#include "nsStringGlue.h"
#include "nsISelection.h"
#include "nsISelectionController.h"
#include "nsISelectionDisplay.h"
#include "nsIWebBrowser.h"
#include "nsIWebBrowserChrome.h"
#include "nsIWebBrowserChrome3.h"
#include "JihadLogUri.h"   // T-686: an address as the log shows it   // ShouldLoadURI: the system's handoffs (mailto:, tel:, ...) before any channel
#include "JihadHoldAnswer.h"   // T-707: the hit test's answer (a held email or phone link's kind and its copy)
#include "nsIEmbeddingSiteWindow.h"
#include "nsIInterfaceRequestor.h"
#include "nsIBaseWindow.h"
#include "nsIWebNavigation.h"
#include "nsISHistory.h"
#include "nsIWebBrowserFind.h"
#include "nsIWebBrowserFocus.h"
#include "nsIFocusManager.h"         // GetFocusedElement — reconcile edit target after Focus (F-225)
#include "nsIWebProgress.h"
#include "nsIWebProgressListener.h"
#include "nsIURI.h"
#include "JihadRuntimePaths.h"      // RuntimeProfileDir (Flash availability)
#include "JihadCrashGuard.h"        // note each top-level load that starts
#include "nsIObserverService.h"     // NotifyChrome: hand a page to a bundled JS component
#include "nsISupportsPrimitives.h"   // FormFillTap: the question and its answer in one nsISupportsString
#include "imgIEncoder.h"            // PNG out of a frame (bookmark thumbnails)
#include "mozilla/gfx/2D.h"         // T-688: the frame an image shows (SourceSurface), for Copy Image and a wallpaper's PNG
#include "nsComponentManagerUtils.h" // do_CreateInstance
#include "nsIInputStream.h"
#include <sys/stat.h>               // chmod
#include <sys/statvfs.h>            // T-689: room left after an image's save
#include <fcntl.h>                  // T-689: the wallpaper's scratch file made before the persist opens it
#include <unistd.h>                 // access
#include "nsIWindowProvider.h"      // window.open -> a new card (PageChrome::ProvideWindow)
#include "nsIChannel.h"
#include "nsIHttpChannel.h"         // content-nav request method (POST vs GET re-drive)
#include "nsIDOMNodeList.h"
#include "nsIImageLoadingContent.h"  // T-687: the image under a point, the source it shows
#include "imgIRequest.h"
#include "imgIContainer.h"
#include "nsIWebBrowserPersist.h"     // T-687: the image saved from what the engine loaded
#include "imgITools.h"                // T-688: the frame shown in PNG for the clipboard
#include "nsITransferable.h"
#include "nsIClipboard.h"
#include "nsIStringStream.h"
#include "nsICommandManager.h"
#include "nsIDOMHTMLElement.h"
#include "nsIDOMHTMLDocument.h"
#include "nsIDOMHTMLIFrameElement.h"
#include "nsIDOMHTMLFrameElement.h"
#include "nsIDOMClientRect.h"
#include "nsIDOMDocument.h"
#include "nsIMIMEService.h"
#include "nsIURL.h"
#include "nsIFile.h"
#include "nsILoadContext.h"
#include "nsISSLStatus.h"
#include "nsIBadCertListener2.h"
#include "nsIX509Cert.h"
#include "nsIX509CertValidity.h"     // notAfter, to say EXPIRED rather than "not valid now"
#include "nsICertOverrideService.h"
#include "nsITransportSecurityInfo.h" // the failed handshake's own error code (errorCode), not the socket's last one
#include "secerr.h"                  // SEC_ERROR_* (-I dist/include/nss)
#include "sslerr.h"                  // SSL_ERROR_BAD_CERT_DOMAIN
#include "mozpkix/pkixnss.h"         // MOZILLA_PKIX_ERROR_*
#include "nsIDOMClientRect.h"
#include "nsICookieManager.h"        // cookie persistence probe (browser-services R2)
#include "nsICookieService.h"
#include "nsIIOService.h"
#include "nsIChannel.h"
#include "nsILoadInfo.h"
#include "nsIContentPolicy.h"
#include "nsICookie2.h"
#include "nsISimpleEnumerator.h"
#include <ctime>
#include "nsWeakReference.h"
#include "nsIWeakReferenceUtils.h"
#include "nsThreadUtils.h"
#include "nsIThread.h"
#include "nsIDOMWindowUtils.h"
#include <sys/syscall.h>   // T-502: __ARM_NR_cacheflush
#include <unistd.h>
#include "mozIDOMWindow.h"
#include "nsIInterfaceRequestor.h"
#include "nsIDocShell.h"
// nsIDocument complete before nsIPresShell.h: since UXP RB_20261006 (constructable style sheets) the
// StyleSheet.h it pulls in holds a RefPtr<nsIDocument> with inline users.
#include "nsIDocument.h"
#include "nsIEventListenerService.h"   // T-690: does the page listen for contextmenu where a link or image is held
#include "nsIDOMEventTarget.h"
#include "nsIPresShell.h"            // FlushPendingNotifications(Flush_Layout), ResizeReflow
#include "nsIDOMXULDocument.h"       // T-527: GpuRootless
#include "nsIContentViewer.h"
#include "nsIDOMDocument.h"          // document.readyState (load-complete fallback)
#include "nsIDOMHTMLDocument.h"      // body: the viewport scroller of a quirks-mode document (ScrollTo)
#include "nsIDOMDocumentXBL.h"       // reach XBL anonymous content (chrome UI controls)
#include "inIDOMUtils.h"             // getChildrenForNode(anon): the NAC walk nsIDOMDocumentXBL cannot do
#include "nsISSLStatusProvider.h"    // pull the server cert off a failed TLS channel
#include "nsISecureBrowserUI.h"       // the loaded page's certificate (the address-bar padlock)
#include "nsISSLStatus.h"
#include "nsIDOMNodeList.h"          // JihadTypingSelfTest: enumerate <input> elements
#include "nsIDOMHTMLMediaElement.h"  // T-601: a media key on the page's media (the external interface; libxul's HTMLMediaElement.h is internal)
#include "nsIDOMWindow.h"            // content window -> document (GetTitle)
#include "nsIDOMHTMLIFrameElement.h" // a tapped frame's document (jihadIsInsideFrameOf)
#include "nsIDOMHTMLFrameElement.h"
#include "nsIFrameLoader.h"          // a frame's docshell without script (EditableAt, T-654)
#include "nsIDOMElement.h"           // elementFromPoint (clickAt target hit-test)
#include "nsIDOMHTMLElement.h"       // DOMClick() — button / JS-onclick activation
#include "nsIDOMHTMLAnchorElement.h" // resolve <a href> at a tap -> direct navigation
#include "nsIDOMHTMLImageElement.h"  // hit-test: <img> src/alt for the adapter's HitTest JSON
#include "nsIDOMHTMLSelectElement.h" // <select> dropdown -> card-native popup (Atlas model)
#include "nsIDOMHTMLOptionElement.h"
#include "nsIDOMHTMLOptGroupElement.h" // a disabled <optgroup> disables its options (apply guard)
#include "nsIDOMHTMLOptionsCollection.h"
#include "nsIDOMNode.h"              // walk up to the nearest anchor ancestor
#include "nsIObjectLoadingContent.h" // hasRunningPlugin: which <embed> is a LIVE plugin (R7)
#include <cctype>                    // toupper/tolower for editable tag/type checks
#include <cstdlib>                   // free() for XPCOM out-arrays (nsIX509Cert::getRawDER)

// Which certificate errors a user may override (cavekit-certificate-trust.md R7). This is the set
// the engine's own override check accepts — SSLServerCertVerification.cpp's
// DetermineCertOverrideErrors: an unknown or invalid issuer, a disabled signature algorithm, a
// weak key, a validity-time problem, a name mismatch. Every other failure of the security module
// (a REVOKED certificate first of all; an OCSP failure the policy requires; a pinning failure)
// the engine refuses whatever override is on record, so a Trust Once/Always dialog for it was a
// question with no answer: measured 2026-10-25, revoked.grc.com and DigiCert's revoked demo hosts
// got the dialog with Trust Always, and accepting reloaded into the same failure. Those are
// failed loads (cavekit-ui-shell R3), reported with the engine's own alert naming the error.
static bool JihadOverridableCertError(int32_t e) {
  switch (e) {
    case SEC_ERROR_CERT_SIGNATURE_ALGORITHM_DISABLED:
    case SEC_ERROR_EXPIRED_ISSUER_CERTIFICATE:
    case SEC_ERROR_UNKNOWN_ISSUER:
    case SEC_ERROR_CA_CERT_INVALID:
    case mozilla::pkix::MOZILLA_PKIX_ERROR_CA_CERT_USED_AS_END_ENTITY:
    case mozilla::pkix::MOZILLA_PKIX_ERROR_INADEQUATE_KEY_SIZE:
    case mozilla::pkix::MOZILLA_PKIX_ERROR_V1_CERT_USED_AS_CA:
    case mozilla::pkix::MOZILLA_PKIX_ERROR_NOT_YET_VALID_ISSUER_CERTIFICATE:
    case mozilla::pkix::MOZILLA_PKIX_ERROR_EMPTY_ISSUER_NAME:
    case SEC_ERROR_INVALID_TIME:
    case SEC_ERROR_EXPIRED_CERTIFICATE:
    case mozilla::pkix::MOZILLA_PKIX_ERROR_NOT_YET_VALID_CERTIFICATE:
    case SSL_ERROR_BAD_CERT_DOMAIN:
      return true;
    default:
      return false;
  }
}
#include "nsIDOMHTMLLabelElement.h"  // resolve a tapped <label> to its control (VKB, avoid focus-crash)
#include "nsIDOMHTMLInputElement.h"  // InsertText: type by DOM value mutation (no focus)
#include "nsIDOMHTMLTextAreaElement.h"
#include "nsIDOMHTMLButtonElement.h" // tapped <button type=submit> -> FireFormSubmit
#include "nsIDOMEventListener.h"     // engine-driven focus/blur -> VKB (Atlas IM-context port)
#include "nsIDOMEventTarget.h"
#include "nsIDOMEvent.h"
#include "nsIDOMHTMLFormElement.h"   // HandleEnter: submit the focused input's form
#include "nsIDOMEvent.h"             // dispatch 'input' so controlled/React fields see edits (F-238)
#include "nsIDOMEventTarget.h"
#include "nsIPrefBranch.h"
#include "nsIPrefService.h"          // GetDefaultBranch — the card's settings are DEFAULTS (R2/R5)
#include "nsICookieManager.h"
#include "nsICacheStorageService.h"
#include "nsServiceManagerUtils.h"
#include "nsIScriptSecurityManager.h" // DebugRunChromeJs: system principal for javascript: probes
#include "nsIPrincipal.h"
#include "nsIScriptObjectPrincipal.h"   // a document's own principal (a re-driven load's trigger)
#include "JihadUserAgent.h"          // JIHAD_USER_AGENT (shared UA string)

#include "JihadGpuLog.h"   // T-512: JIHAD_GPU_LOG

namespace jihad {

void jihadTimelineMark(const char* what);   // BrowserPageGoanna.cpp (T-631, T-646: the first page's load split)

// XPCOM chrome + progress listener for one page. Refcounted; owns the browser.
static already_AddRefed<nsIDocShell> GetDocShell(nsIWebBrowser* wb);   // defined further down
static already_AddRefed<nsIDOMWindowUtils> GetWindowUtils(nsIWebBrowser* wb);   // the same

class PageChrome final : public nsIWebBrowserChrome3,
                         public nsIEmbeddingSiteWindow,
                         public nsIInterfaceRequestor,
                         public nsIWebProgressListener,
                         public nsIBadCertListener2,
                         public nsIDOMEventListener,
                         public nsIWindowProvider,
                         public nsSupportsWeakReference
{
public:
  NS_DECL_ISUPPORTS
  NS_DECL_NSIWEBBROWSERCHROME
  NS_DECL_NSIWEBBROWSERCHROME2
  NS_DECL_NSIWEBBROWSERCHROME3  // ShouldLoadURI: a navigation to mailto:, tel:, ... asked of the card's rules first
  NS_DECL_NSIEMBEDDINGSITEWINDOW
  NS_DECL_NSIINTERFACEREQUESTOR
  NS_DECL_NSIWEBPROGRESSLISTENER
  NS_DECL_NSIBADCERTLISTENER2
  NS_DECL_NSIDOMEVENTLISTENER   // engine focus/blur -> VKB state (Atlas IM-context port)
  NS_DECL_NSIWINDOWPROVIDER     // window.open -> msgCreatePage (a new card)

  PageChrome(int w, int h) : mDone(false), mLoadFailed(false), mRedirected(false),
                             mCertError(false),
                             mCertFlagsValid(false), mCertUntrusted(false),
                             mCertDomainMismatch(false), mCertTimeInvalid(false),
                             mProgrammaticLoad(true),
                             mLinkClicked(false), mLinkIsPost(false), mErrorStatus(NS_OK), mCertPort(443),
                             mProgressPct(0), mEngineFocusIsText(false), mEngineFocusEvent(false),
                             mUserInteracted(false), mSameDocLocation(false), mW(w), mH(h) {}
  bool mDone;
  bool mLoadFailed;          // last load ended in a network error
  bool mRedirected;          // the main document was redirected during this load
  bool mCertError;           // last load failed on an (overridable) cert error
  // What was actually WRONG with the certificate, straight from nsISSLStatus.
  // The failing nsresult alone cannot answer this (the document status for a
  // rejected handshake is a transport-level code), and these three booleans are
  // almost exactly the distinctions the card's message table draws.
  bool mCertFlagsValid;      // nsISSLStatus was seen, so the three below mean something
  bool mCertUntrusted;
  bool mCertDomainMismatch;
  bool mCertTimeInvalid;
  bool mProgrammaticLoad;    // current load was started by a command (not a link)
  bool mLinkClicked;         // a content-initiated (link) navigation was seen
  bool mLinkIsPost;          // ...and it was a non-GET (POST) request (not re-driven — F-262)
  nsCString mLinkUrl;        // its target URL
  // The referrer the engine's own request carried, and its policy: a re-drive repeats
  // exactly these (empty = the page sent none: rel=noreferrer, a no-referrer policy).
  nsCString mLinkReferrer;
  uint32_t mLinkReferrerPolicy = 0;
  // ...and WHO started it: the principal of the document the navigation leaves. A re-drive
  // must load as that page, never as the system — with no referrer and no explicit principal,
  // docshell uses the SYSTEM principal (nsDocShell::LoadURI), which would let a page reach
  // file: or a top-level data: document through us (inspector 2026-10-06, P1).
  nsCOMPtr<nsIPrincipal> mLinkTrigger;
  nsCOMPtr<nsIPrincipal> mClickTrigger;   // the same for a tapped link: its own document's
  nsCOMPtr<nsIPrincipal> mNextTrigger;    // the one the next page-initiated LoadUrl uses
  // the window of the last Find's match (a frame or the page): the next step goes on from there, whatever the focus
  nsWeakPtr mLastFindFrame;
  // A script's history.back()/go() is a TRAVERSAL into an entry this session already loaded —
  // possibly a file:, data: or privileged about: one the page itself could never load. Docshell
  // does not check a traversal against the calling page, so neither may the re-drive: it keeps
  // its old system-principal behaviour for these (inspector 2026-10-07).
  bool mLinkIsHistory = false;
  bool mNextIsHistory = false;
  nsresult mErrorStatus;     // the failing nsresult
  nsCString mFailedUrl;      // URL that failed
  nsCString mCertHost;       // host of the cert error
  int32_t mCertPort;         // port of the cert error
  int32_t mProgressPct;      // aggregate load progress 0..99 during a load (100 emitted on completion)
  nsCOMPtr<nsIX509Cert> mCertCert;   // the untrusted server cert (for override)
  nsCOMPtr<nsIDOMElement> mFocusedEditable;  // last-tapped editable, marked for InsertText DOM mutation
  nsCOMPtr<nsIDOMElement> mPendingInputEl;   // element that was edited + needs an 'input' event (F-266)
  // T-691: the field a finger's hold was on. A card's own menu for it (Mochi's sheet) takes the plugin's focus and the
  // field loses its own; text inserted while no field has the focus (that menu's Paste) goes to this field, given its
  // focus back first. A point would not do: between the hold and the menu's tap the keyboard goes down and the page
  // scrolls (image-menu-copy on Mochi, 2026-11-30: the click meant for the editor landed on the field under it).
  // Kept for a minute at most; dropped at the next click anywhere, at a hold on anything else, at a new load, and when
  // it is no longer in a shown document or no longer takes edits. The focus is given from the pump only
  // (FocusHeldEditable: it runs the page's focus handlers), never from the socket callback an insert arrives on.
  nsCOMPtr<nsIWeakReference> mEditableAt;     // EditableAt's last answer
  nsCOMPtr<nsIWeakReference> mHeldEditable;   // ... kept by KeepHeldEditable (a hold's)
  int64_t mHeldEditableMs = 0;
  // The field whose VALUE this daemon has edited since it took focus, and what the value was before
  // the first of those edits. Every edit here goes through the value setter, which the engine treats
  // as a script write: it moves the control's own "value at focus" along with it, so the engine never
  // fires `change` when the field is left. FlushPendingChangeEvent does it instead.
  nsCOMPtr<nsIDOMElement> mEditedEl;
  nsString mEditedBaseline;
  nsCString mNewWindowUrl;   // address a script asked to open in a new window (ProvideWindow)
  void NoteValueEdit(nsIDOMElement* el, const nsAString& before) {
    if (el == mEditedEl) return;
    mEditedEl = el; mEditedBaseline = before;
  }
  // Engine-driven focus state (Atlas IM-context port): capture-phase focus/blur on the top
  // document land in HandleEvent, which records the ENGINE's view of whether a text control is
  // focused. GoannaRenderPage::PollEngineFocus merges this into the VKB state machine each pump
  // tick, so a page that moves/removes focus by SCRIPT (SPA login flows, blur() calls, focus
  // wedged after multi-site sessions — device T4) drives msgEditorFocused without a tap.
  nsCOMPtr<nsIDOMEventTarget> mFocusListenTarget;  // doc the focus/blur pair is registered on
  bool mPaintWatching = false;   // T-584: jihadPageCommands.js answered a paint asking (GoannaRenderPage::PaintedOutside)
  bool mPaintAsked = false;      // ... and an asking was sent (its listener may be on the window's root: PaintWatchOff)
  bool mEngineFocusIsText;    // engine focus currently on a text control / contentEditable
  bool mEngineFocusEvent;     // focus/blur seen since the last PollEngineFocus drain
  bool mTitleChanged = false; // SetTitle seen since the last TakeTitleChanged drain
  // T-711, T-713: the top document's load ended in a handoff (a server's redirect to a mailto:, tel: or sms: address,
  // OnStateChange): no document came. Drained by TakeEndedInHandoff at the load's completion (no history entry).
  bool mEndedInHandoff = false;
  // A lightweight-theme ("persona") request from the page: the InstallBrowserTheme /
  // PreviewBrowserTheme / ResetBrowserThemePreview events a theme site dispatches on an element
  // carrying the theme's JSON in data-browsertheme (Firefox 52, Pale Moon and Basilisk all do
  // it this way). Kept until the pump drains it (TakeThemeEvent); a newer one replaces an
  // undrained one — the last request is the one the user made.
  std::string mThemeKind;     // "install" | "preview" | "reset" | "" (none pending)
  std::string mThemeJson;
  std::string mThemeOrigin;   // the document that dispatched it, read AT the event (the page
  std::string mThemeBase;     // may navigate before the pump drains it) and its base URI
  bool mUserInteracted;       // a tap happened since this page's load started (Atlas autofocus
                              // gate: a page that AUTOFOCUSES on load must not grab the VKB)
  // A same-document location change (fragment edit, pushState/replaceState) happened since the
  // last drain. These produce NO load lifecycle at all — no STATE_START, no STATE_STOP — so the
  // completion boundary that normally reports the url never runs and the card keeps showing the
  // previous one. Drained by GoannaRenderPage::TakeSameDocumentLocation each pump tick.
  bool mSameDocLocation;
  int32_t mW, mH;
  nsCOMPtr<nsIWebBrowser> mBrowser;
private:
  ~PageChrome() {}
};

NS_IMPL_ISUPPORTS(PageChrome, nsIWebBrowserChrome, nsIWebBrowserChrome2, nsIWebBrowserChrome3, nsIEmbeddingSiteWindow,
                  nsIInterfaceRequestor, nsIWebProgressListener,
                  nsIBadCertListener2, nsIDOMEventListener, nsIWindowProvider,
                  nsISupportsWeakReference)

// The card's handoff rules asked for an address (the daemon's JihadHandoffWatch, BrowserPageGoanna.cpp, by the page's
// top outer window id): 1 when one took it (the card was told and opens the app), 2 when one took it and the daemon's
// gate dropped it (nothing launched, the load stopped all the same), 3 when it was too long to hand off (T-712: nothing
// opened, the load stopped), 0 when none did, -1 when the page has no window to ask for. Logs nothing: its callers say the scheme alone (cavekit-email-phone-links.md R7).
// aKind: "popup" for a script's new window (the daemon's gate lets one launch through for each tap, T-711 review F1).
static int JihadAskHandoff(nsIWebBrowser* browser, const nsACString& spec, const char16_t* aKind = nullptr) {
  nsCOMPtr<nsIDOMWindowUtils> u = browser ? GetWindowUtils(browser) : nullptr;
  uint64_t id = 0;
  if (!u || NS_FAILED(u->GetOuterWindowID(&id)) || !id) return -1;
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  nsCOMPtr<nsISupportsString> q = do_CreateInstance(NS_SUPPORTS_STRING_CONTRACTID);
  if (!obs || !q) return 0;
  nsAutoCString ask;
  ask.AppendInt(id); ask.Append(' '); ask.Append(spec);
  q->SetData(NS_ConvertUTF8toUTF16(ask));
  obs->NotifyObservers(q, "jihad-handoff-ask", aKind);
  nsAutoString a; q->GetData(a);
  return a.EqualsLiteral("1") ? 1 : a.EqualsLiteral("2") ? 2 : a.EqualsLiteral("3") ? 3 : 0;   // 2 dropped, 3 too long
}

// A page asked for a new window. The engine consults the embedder's nsIWindowProvider (reached
// through this object's GetInterface) before it tries to create one itself — and this embedding
// has no window creator, so until this existed every window.open() threw NS_ERROR_FAILURE and the
// popup setting changed nothing a user could see (measured 2026-10-01: `POPUP:blocked
// NS_ERROR_FAILURE` with the blocker on AND off).
//
// The frozen contract already has the answer: msgCreatePage(identifier), which every card turns
// into a new card that connects carrying that identifier. So:
//   * script (window.open) with a web address  -> remember the address, refuse the window here
//     (NS_ERROR_ABORT makes window.open return null rather than throw), and let the pump tell the
//     card. The new card is a separate page: the opener gets no window handle. That is the same
//     shape as a blocked popup to the page, and a working "open in a new card" to the user.
//   * a link or form with a target (not script)   -> the window that asked. A form may be a POST,
//     which an address handed to a new card cannot carry, and the tap path already opens
//     target=_blank links in place.
//   * anything else (no address, or a scheme a page has no business sending a card to — the
//     card-side openUrl does not run the engine's load-URI check) -> refused.
// The popup blocker runs BEFORE this: with it on, only a call made from a user gesture gets here.
// Called inside page script: record only.
NS_IMETHODIMP PageChrome::ProvideWindow(mozIDOMWindowProxy* aParent, uint32_t, bool aCalledFromJS,
                                        bool, bool, nsIURI* aURI, const nsAString&,
                                        const nsACString&, bool, bool* aWindowIsNew,
                                        mozIDOMWindowProxy** aReturn) {
  NS_ENSURE_ARG_POINTER(aReturn);
  *aReturn = nullptr;
  if (aWindowIsNew) *aWindowIsNew = false;
  if (!aCalledFromJS) {
    if (!aParent) return NS_ERROR_ABORT;
    NS_ADDREF(*aReturn = aParent);
    return NS_OK;
  }
  nsAutoCString scheme, spec;
  if (aURI) { aURI->GetScheme(scheme); aURI->GetSpec(spec); }
  if (scheme.EqualsLiteral("http") || scheme.EqualsLiteral("https") || scheme.EqualsLiteral("ftp")) {
    mNewWindowUrl = spec;
    fprintf(stderr, "[jihad-bs] window.open: handing the address to a new card\n");
  } else if (jihad::PersonalLinkScheme(spec.get())) {
    // T-711, T-713 (cavekit-email-phone-links.md R4, R6): a script's new window for a mailto:, tel: or sms: address
    // opens the system's app, as a navigation to it does (ShouldLoadURI), and no card: one would be left empty. A
    // window.open the popup blocker stops never gets here; jihadContentBlocker.js hands that one off (DOMPopupBlocked).
    const int took = JihadAskHandoff(mBrowser, spec, u"popup");
    fprintf(stderr, "[jihad-bs] window.open: a %s: address %s\n", scheme.get(),
            took == 1 ? "handed off, no card" : took == 2 ? "dropped, no card" : took == 3 ? "refused (too long), no card" :
            took < 0 ? "refused (no window to ask for)" : "refused (not handed off)");
  } else {
    fprintf(stderr, "[jihad-bs] window.open: refused (scheme [%s])\n", scheme.get());
  }
  return NS_ERROR_ABORT;
}

// Cert error hook (R5): called during a bad TLS handshake with the SSL status
// (which carries the untrusted server cert) BEFORE the connection fails. We
// capture the cert + host/port and return false (don't silently proceed) so the
// error surfaces as an SSL-confirm; on accept, AcceptCurrentCert adds a validity
// override and a reload then handshakes clean (this hook isn't called again).
NS_IMETHODIMP PageChrome::NotifyCertProblem(nsIInterfaceRequestor*,
                                            nsISSLStatus* status,
                                            const nsACString& targetSite,
                                            bool* _retval) {
  if (_retval) *_retval = false;   // surface the error (reject by default)
  if (status) {
    nsCOMPtr<nsIX509Cert> cert;
    status->GetServerCert(getter_AddRefs(cert));
    if (cert) {
      mCertError = true;
      mCertCert = cert;
      // Why the certificate is bad, while we still have something that knows.
      // The nsresult the document stop reports is a transport-level code
      // (0x805a2fe3 on our own self-signed test), so it cannot be decoded into
      // "untrusted" vs "wrong host" vs "out of date" — these can.
      bool untrusted = false, mismatch = false, badTime = false;
      status->GetIsUntrusted(&untrusted);
      status->GetIsDomainMismatch(&mismatch);
      status->GetIsNotValidAtThisTime(&badTime);
      mCertFlagsValid = true;
      mCertUntrusted = untrusted;
      mCertDomainMismatch = mismatch;
      mCertTimeInvalid = badTime;
      // targetSite is "host:port".
      nsCString site(targetSite);
      int32_t colon = site.RFindChar(':');
      if (colon >= 0) {
        mCertHost = Substring(site, 0, colon);
        nsCString portStr(Substring(site, colon + 1));
        mCertPort = atoi(portStr.get());
      } else {
        mCertHost = site; mCertPort = 443;
      }
    }
  }
  return NS_OK;
}

NS_IMETHODIMP PageChrome::GetInterface(const nsIID& aIID, void** r) { return QueryInterface(aIID, r); }
NS_IMETHODIMP PageChrome::SetStatus(uint32_t, const char16_t*) { return NS_OK; }
NS_IMETHODIMP PageChrome::SetStatusWithContext(uint32_t, const nsAString&, nsISupports*) { return NS_OK; }
NS_IMETHODIMP PageChrome::OnBeforeLinkTraversal(const nsAString& aTarget, nsIURI*, nsIDOMNode*, bool, nsAString& aOut) {
  aOut = aTarget;   // the link's own target, as without this interface
  return NS_OK;
}
NS_IMETHODIMP PageChrome::ReloadInFreshProcess(nsIDocShell*, nsIURI*, nsIURI*, nsIPrincipal*, bool* r) { *r = false; return NS_OK; }
// THE SYSTEM'S HANDOFFS (cavekit-navigation-events.md R6, 2026-11-28). The docshell asks this of every load, before it
// makes a channel. A mailto:, tel: or sms: address has no channel here: the engine's external protocol handler finds
// no handler on this system and the load fails at once as an unknown protocol, so the content policy, which UXP asks
// only when a channel opens, never saw one (handoff2.sh: "Unknown Protocol" in the three shells). The card's rules
// (the system's list, given by each shell) are asked here, through the daemon's handoff watch; a rule that takes the
// address stops the load, the page staying where it is, and the card opens the app. The web's own schemes pass.
// T-711, T-713: one door for the page's every way to a mailto:, tel: or sms: address that loads in place: a link, a
// script's location, a form's action, a meta refresh, and a frame's (a frame's docshell has the page's tree owner, so
// its loads ask this chrome too). A link's _blank target in the page comes here too (ProvideWindow gives a link the
// page's own window); in a frame the docshell asks the content policy first (jihadContentBlocker.js, the frame's
// element), which hands it off. Stopped here, before the docshell's Stop(): no load starts, no history entry, the page
// and the frame stay. Such an address no rule takes is handed to the card all the same (handOffPersonalLink).
NS_IMETHODIMP PageChrome::ShouldLoadURI(nsIDocShell* aDocShell, nsIURI* aURI, nsIURI*, nsIPrincipal*, bool* r) {
  *r = true;
  if (!aURI) return NS_OK;
  nsAutoCString scheme;
  if (NS_FAILED(aURI->GetScheme(scheme)) || scheme.IsEmpty()) return NS_OK;
  static const char* const kWeb[] = {"http", "https", "about", "data", "blob", "file", "javascript", "view-source",
                                     "wyciwyg", "resource", "chrome", "ftp", "moz-extension", "moz-icon", nullptr};
  for (const char* const* w = kWeb; *w; ++w) if (scheme.EqualsASCII(*w)) return NS_OK;
  // T-711 review F2: a sandboxed frame allowed neither popups nor its top's navigation (the docshell being navigated:
  // its sandbox flags, SANDBOXED_AUXILIARY_NAVIGATION 0x2 and SANDBOXED_TOPLEVEL_NAVIGATION 0x4, nsSandboxFlags.h)
  // opens no app: refused, and not loaded either (an unknown protocol's error page in the frame)
  uint32_t sandbox = 0;
  if (aDocShell && NS_SUCCEEDED(aDocShell->GetSandboxFlags(&sandbox)) && (sandbox & 0x2) && (sandbox & 0x4)) {
    fprintf(stderr, "[jihad-bs] navigation to a %s: address: refused (a sandboxed frame)\n", scheme.get());
    *r = false;
    return NS_OK;
  }
  nsAutoCString spec;
  aURI->GetSpec(spec);
  const int asked = JihadAskHandoff(mBrowser, spec);
  if (asked < 0) {
    fprintf(stderr, "[jihad-bs] navigation to a %s: address: no window to ask for\n", scheme.get());
    return NS_OK;
  }
  const bool took = asked > 0;
  // the scheme only: the address is a person's
  fprintf(stderr, "[jihad-bs] navigation to a %s: address: %s\n", scheme.get(),
          asked == 2 ? "dropped, not loaded" : asked == 3 ? "refused (too long), not loaded" :
          took ? "handed off, not loaded" : "no rule took it, loaded");
  *r = !took;
  return NS_OK;
}
NS_IMETHODIMP PageChrome::GetWebBrowser(nsIWebBrowser** b) { NS_IF_ADDREF(*b = mBrowser); return NS_OK; }
NS_IMETHODIMP PageChrome::SetWebBrowser(nsIWebBrowser* b) { mBrowser = b; return NS_OK; }
NS_IMETHODIMP PageChrome::GetChromeFlags(uint32_t* f) { *f = 0; return NS_OK; }
NS_IMETHODIMP PageChrome::SetChromeFlags(uint32_t) { return NS_OK; }
NS_IMETHODIMP PageChrome::DestroyBrowserWindow() { return NS_OK; }
NS_IMETHODIMP PageChrome::SizeBrowserTo(int32_t, int32_t) { return NS_OK; }
NS_IMETHODIMP PageChrome::ShowAsModal() { return NS_OK; }
NS_IMETHODIMP PageChrome::IsWindowModal(bool* r) { *r = false; return NS_OK; }
NS_IMETHODIMP PageChrome::ExitModalEventLoop(nsresult) { return NS_OK; }
NS_IMETHODIMP PageChrome::SetDimensions(uint32_t, int32_t, int32_t, int32_t, int32_t) { return NS_OK; }
NS_IMETHODIMP PageChrome::GetDimensions(uint32_t, int32_t* x, int32_t* y, int32_t* cx, int32_t* cy) {
  if (x) *x = 0; if (y) *y = 0; if (cx) *cx = mW; if (cy) *cy = mH; return NS_OK;
}
NS_IMETHODIMP PageChrome::SetFocus() { return NS_OK; }
NS_IMETHODIMP PageChrome::GetVisibility(bool* v) { *v = true; return NS_OK; }
NS_IMETHODIMP PageChrome::SetVisibility(bool) { return NS_OK; }
NS_IMETHODIMP PageChrome::GetTitle(char16_t** t) { *t = nullptr; return NS_OK; }
// The engine calls this on EVERY title change of the top document (nsDocument::
// DoNotifyPossibleTitleChange -> the docshell's nsIBaseWindow -> here), load-time or later. A
// page that changes document.title after its load (a mail count, a chat, a test page
// reporting a result) used to keep the card's old title: the daemon sent the title only at the
// load boundary. Noted here; the pump re-sends it (TakeTitleChanged). Device 2026-10-06.
NS_IMETHODIMP PageChrome::SetTitle(const char16_t*) { mTitleChanged = true; return NS_OK; }
NS_IMETHODIMP PageChrome::GetSiteWindow(void** w) { *w = nullptr; return NS_OK; }
NS_IMETHODIMP PageChrome::Blur() { return NS_OK; }
// NS_BINDING_ABORTED — a cancelled navigation (e.g. navigating away / teardown),
// which is NOT a load error and can arrive late, bleeding into the next load.
static const nsresult kBindingAborted = (nsresult)0x804B0002;
// NS_ERROR_NO_CONTENT — "the channel opened, no data will come": what the engine's own external protocols end a load
// with (a helper app's scheme, nsDocShell's "ie. mailto://"). Here it is a server's redirect of the top document to a
// mailto:, tel: or sms: address that jihadContentBlocker.js handed to the card's handoff and ended (T-711, T-713): no
// document, the page stays. Neither a failure nor a navigation of the page's.
static const nsresult kNoContent = (nsresult)0x804B0011;
// NS_BINDING_REDIRECTED — the document channel was replaced by a server 3xx redirect. This is
// NOT the end of the navigation (the redirect target keeps loading) and NOT a failure, so its
// STATE_STOP must not complete the load or reset mProgrammaticLoad — otherwise the redirect
// target's STATE_START is misread as a content-initiated link nav and re-driven via openUrl,
// which aborts the in-flight redirect and loops forever (breaks every http->https/www-redirecting
// site: google, iana.org, most https). It is NS_FAILED-category, so it must also be excluded from
// the failed-load check below.
static const nsresult kBindingRedirected = (nsresult)0x804B0003;

NS_IMETHODIMP PageChrome::OnStateChange(nsIWebProgress* aWebProgress, nsIRequest* aRequest, uint32_t f, nsresult aStatus) {
  // Only the TOP-LEVEL document drives page-level events (Codex P1): an iframe's
  // document load must not set the page's redirected/cert/failed/link state.
  bool top = false;
  if (aWebProgress && mBrowser) {
    nsCOMPtr<mozIDOMWindowProxy> pw; aWebProgress->GetDOMWindow(getter_AddRefs(pw));
    nsCOMPtr<mozIDOMWindowProxy> cw; mBrowser->GetContentDOMWindow(getter_AddRefs(cw));
    top = pw && cw && pw == cw;
  }
  // A redirect of the main document (R4 url-redirected). STATE_REDIRECTING fires
  // on the document request before the new location is followed.
  if (top && (f & STATE_REDIRECTING) && (f & STATE_IS_DOCUMENT)) mRedirected = true;
  // Link-clicked (R6): a top-level document load that STARTs while we did not
  // initiate it via a command (BeginLoad sets mProgrammaticLoad) is a
  // content-initiated (link/anchor) navigation. Capture its target.
  // T-600: the engine's own page for a failed load (about:neterror, about:certerror, about:blocked; error pages are on,
  // jihad-platform-prefs.js) is loaded by the docshell right after the failure: it is not a navigation of the page's
  // (no re-drive, no link capture) and it must not clear the failure it reports (the card covers it with its own panel)
  bool errorPage = false;
  if (top && (f & STATE_START) && (f & STATE_IS_DOCUMENT)) {
    nsCOMPtr<nsIChannel> ech = do_QueryInterface(aRequest);
    nsCOMPtr<nsIURI> eu; if (ech) ech->GetURI(getter_AddRefs(eu));
    nsAutoCString es; if (eu) eu->GetSpec(es);
    errorPage = StringBeginsWith(es, NS_LITERAL_CSTRING("about:neterror")) ||
                StringBeginsWith(es, NS_LITERAL_CSTRING("about:certerror")) ||
                StringBeginsWith(es, NS_LITERAL_CSTRING("about:blocked"));
    if (errorPage) {
      // up to its "&u=": what follows is the failed address (a mailto:'s address, a tel:'s number: R7)
      const int32_t cut = es.Find("&u=");
      fprintf(stderr, "[jihad-bs] the engine's error page for the failed load (%.60s): the failure kept\n",
              nsAutoCString(cut >= 0 ? Substring(es, 0, cut) : Substring(es, 0)).get());
    }
    else mEndedInHandoff = false;   // a new load of the page's: an earlier one's handoff is not its end
  }
  if (top && (f & STATE_START) && (f & STATE_IS_DOCUMENT) && !mProgrammaticLoad && !errorPage) {
    mLinkClicked = true;
    mLinkIsPost = false;
    // Reset the per-load completion/failure state HERE, synchronously with the content nav's real
    // START, so mDone tracks THIS navigation rather than the previous load. Without this, a fast POST
    // that also STOPs before the daemon adopts it (STATE_START is delivered asynchronously while
    // PumpFor runs) would be indistinguishable — mDone would still read the previous load's value, and
    // the daemon would either complete prematurely or reset an already-finished load and stall it to
    // the watchdog (Codex F-332). The daemon's AdoptContentLoad no longer touches mDone; it only marks
    // the nav programmatic while it is still in flight.
    mDone = false; mLoadFailed = false; mRedirected = false; mCertError = false;
    mErrorStatus = NS_OK; mProgressPct = 0;
    mUserInteracted = false;   // new page (content nav): autofocus must not grab the VKB
    // Release the outgoing document (content nav): the focus-listener pair pins it otherwise
    // (see BeginLoad — same inspector P3). Progress-callback context: listener bookkeeping only.
    if (mFocusListenTarget) {
      mFocusListenTarget->RemoveEventListener(NS_LITERAL_STRING("focus"), this, true);
      mFocusListenTarget->RemoveEventListener(NS_LITERAL_STRING("blur"), this, true);
      mFocusListenTarget = nullptr;
    }
    nsCOMPtr<nsIChannel> ch = do_QueryInterface(aRequest);
    if (ch) {
      nsCOMPtr<nsIURI> u; ch->GetURI(getter_AddRefs(u));
      // An about: page's channel already points at what it resolves to (about:addons is a
      // file:///…/extensions.xul inside the bundle): the address the page asked for is the
      // channel's ORIGINAL one. Re-driving the resolved file loaded XUL as a plain file, which
      // the engine refuses ("This page uses an unsupported technology", device 2026-10-08,
      // Settings → Manage Personas).
      {
        nsCOMPtr<nsIURI> orig; ch->GetOriginalURI(getter_AddRefs(orig));
        bool isAbout = false;
        if (orig && NS_SUCCEEDED(orig->SchemeIs("about", &isAbout)) && isAbout) u = orig;
      }
      if (u) u->GetSpec(mLinkUrl);
      // A load the PAGE started (a tapped link, a redirect, script): the crash guard has to
      // know about these too, or it would blame the address the card last asked for.
      if (u && !mLinkUrl.IsEmpty()) jihad::CrashGuardNoteLoad(mLinkUrl.get());
      // Capture the method: a POST content-nav is NOT re-driven (the body may already be on the
      // wire — re-issuing would double the request, Codex F-262); only GET-class navs get the
      // re-drive. The engine completes POSTs; the load watchdog clears the overlay if one stalls.
      nsCOMPtr<nsIHttpChannel> http = do_QueryInterface(ch);
      if (http) { nsAutoCString m; http->GetRequestMethod(m); mLinkIsPost = !m.EqualsLiteral("GET"); }
      // The referrer the engine computed for this request — rel=noreferrer, the document's and
      // the link's referrer policy all applied — which the daemon's re-drive must repeat rather
      // than re-derive (Codex 2026-10-06: a synthesised one leaked urls a page withheld).
      mLinkReferrer.Truncate(); mLinkReferrerPolicy = 0;
      mLinkTrigger = nullptr; mLinkIsHistory = false;
      if (nsCOMPtr<nsIDocShell> ds = GetDocShell(mBrowser)) {    // still the OLD document here
        uint32_t lt = 0; ds->GetLoadType(&lt);                       // ...but already the NEW load's type
        mLinkIsHistory = ((lt & 0xffff) == nsIDocShell::LOAD_CMD_HISTORY);
        nsCOMPtr<nsIContentViewer> cv; ds->GetContentViewer(getter_AddRefs(cv));
        nsCOMPtr<nsIDOMDocument> od; if (cv) cv->GetDOMDocument(getter_AddRefs(od));
        nsCOMPtr<nsIScriptObjectPrincipal> sop = do_QueryInterface(od);
        if (sop && !mLinkIsHistory) mLinkTrigger = sop->GetPrincipal();
      }
      if (http) {
        nsCOMPtr<nsIURI> r; http->GetReferrer(getter_AddRefs(r));
        if (r) r->GetSpec(mLinkReferrer);
        uint32_t p = 0; http->GetReferrerPolicy(&p); mLinkReferrerPolicy = p;
      }
    }
  }
  // the top document's own steps on the timeline (T-646: open url to the first frame took 3.4 s on a local page)
  if (top && (f & STATE_IS_DOCUMENT)) {
    if (f & STATE_START) jihadTimelineMark("doc start");
    else if (f & STATE_TRANSFERRING) jihadTimelineMark("doc transferring");
    else if (f & STATE_STOP) jihadTimelineMark("doc stop");
  }
  if (top && (f & (STATE_START | STATE_STOP))) {
    fprintf(stderr, "[jihad-bs] state top f=0x%x doc=%d win=%d net=%d %s status=0x%x\n",
            f, !!(f & STATE_IS_DOCUMENT), !!(f & STATE_IS_WINDOW), !!(f & STATE_IS_NETWORK),
            (f & STATE_START) ? "START" : "STOP", (unsigned)aStatus);
  }
  if (f & STATE_STOP) {
    // T-711, T-713 (cavekit-email-phone-links.md R4, R6): the top document's request ended by the content blocker's
    // response watch, its server's redirect going to a mailto:, tel: or sms: address the card was given (kNoContent).
    // The load ends (mDone, below) as no failure: no error page, no panel; the card gets the page's own address and
    // title back and no history entry (TakeEndedInHandoff). A page's own navigation the pump has not yet taken is
    // dropped with it: its re-drive would ask the server again and open the app a second time. Logged once, the
    // document's stop (the window's follows with the same status).
    if (top && aStatus == kNoContent && (f & STATE_IS_DOCUMENT)) {
      mEndedInHandoff = true;
      const bool dropped = mLinkClicked;
      mLinkClicked = false;
      fprintf(stderr, "[jihad-bs] the load ended in a handoff (a redirect to an app's address): no document, the page stays%s\n",
              dropped ? "; the page's own navigation dropped, not re-driven" : "");
    }
    // Failed-load (R3, non-cert): scope to the main document so a broken
    // subresource doesn't mark the whole page failed; ignore NS_BINDING_ABORTED
    // (a cancelled nav, can arrive late). First failure only. (Cert errors are
    // captured separately in NotifyCertProblem during the handshake, R5.)
    // T-600 (2026-11-09): the WINDOW's stop counts too. Asked again for a host that just failed, the docshell's www.
    // retry STARTs a document of its own (read above as a new navigation, which clears the failure) and its failure
    // then arrives only on the window's STOP (the negative DNS cache answers at once): the daemon reported such a load
    // as done, and the card showed the engine's page with no panel.
    if (top && NS_FAILED(aStatus) && aStatus != kBindingAborted && aStatus != kBindingRedirected && aStatus != kNoContent &&
        (f & (STATE_IS_DOCUMENT | STATE_IS_WINDOW)) && !mLoadFailed && !mDone) {
      mLoadFailed = true;
      mErrorStatus = aStatus;
      nsCOMPtr<nsIChannel> ch = do_QueryInterface(aRequest);
      if (ch) {
        nsCOMPtr<nsIURI> u; ch->GetURI(getter_AddRefs(u));
        if (u) {
          u->GetSpec(mFailedUrl);
          // A security-module failure on the document is surfaced as an
          // SSL-confirm (R5): nsresult module == NS_ERROR_MODULE_SECURITY(21) +
          // offset(0x45). NOTE (Codex P1): this also catches non-overridable
          // security failures; that is acceptable because rejecting aborts the
          // load either way, and accept (the override) is device-gated. The code
          // is carried so the adapter can distinguish specific errors.
          if ((((uint32_t)aStatus >> 16) & 0x7fff) == (21u + 0x45u)) {
            mCertError = true;
            u->GetHost(mCertHost);
            int32_t p = -1; u->GetPort(&p); mCertPort = (p < 0) ? 443 : p;
            // …AND capture the CERTIFICATE, from the failed channel's security info.
            //
            // Without this, accepting an untrusted certificate could not work at all:
            // `AcceptCurrentCert` needs an nsIX509Cert to hand to
            // RememberValidityOverride, and the only other place one was captured is
            // `NotifyCertProblem` — which never fires in this embedding, because
            // nsIBadCertListener2 is reached through the channel's notification
            // callbacks and nothing routes those to our chrome for the document load.
            // So the state was certErr=1 with cert=null, and every accept fell out of
            // AcceptCurrentCert's first guard: the dialog asked, the user said yes, and
            // the load stayed failed (measured 2026-08-04).
            //
            // This is the same route Firefox's own cert-error page uses: the channel's
            // securityInfo is an nsITransportSecurityInfo that also answers
            // nsISSLStatusProvider, whose nsISSLStatus carries the server certificate.
            nsCOMPtr<nsISupports> secInfo;
            ch->GetSecurityInfo(getter_AddRefs(secInfo));
            nsCOMPtr<nsISSLStatusProvider> prov = do_QueryInterface(secInfo);
            nsCOMPtr<nsISSLStatus> st;
            if (prov) prov->GetSSLStatus(getter_AddRefs(st));
            if (st) st->GetServerCert(getter_AddRefs(mCertCert));
            // Kept as a breadcrumb, not a debug leftover: `status=0` here is the exact
            // reason an accept cannot complete, and it is invisible from anywhere else.
            fprintf(stderr, "[jihad-bs] ssl: cert error on %s:%d secInfo=%d prov=%d status=%d cert=%d\n",
                    mCertHost.get(), mCertPort, (int)!!secInfo, (int)!!prov, (int)!!st,
                    (int)!!mCertCert);
            // NO CERTIFICATE, NO CERTIFICATE QUESTION. The security module also reports
            // failures that have nothing to do with a certificate — a handshake that broke
            // (SSL_ERROR_RX_MALFORMED_SERVER_HELLO, measured 2026-10-05 on a first
            // connection that succeeded on the next try), a protocol the server will not
            // speak. For those there is no certificate to show or to trust, and the dialog
            // ("The security certificate … sent is invalid", with Trust Always) was both
            // untrue and unanswerable: accepting had nothing to accept. They are failed
            // loads, and are reported as one.
            if (!mCertCert) {
              mCertError = false;
              mCertHost.Truncate();
              fprintf(stderr, "[jihad-bs] ssl: no certificate came with that failure — "
                              "reporting a failed connection, not a certificate question\n");
            } else {
              // THE ERROR, not just the module (R7): the security info's errorCode when it
              // is set, else the nsresult's low half (the socket's final error). Measured
              // 2026-10-25 on DigiCert's revoked demo host over TLS 1.3: errorCode was 0 and
              // the final error SSL_ERROR_RX_MALFORMED_SERVER_HELLO (this NSS's label for that
              // refusal, T-534) — not in the set, so a failed load; before, the module check
              // alone had put up Trust Always for it.
              int32_t nss = 0;
              nsCOMPtr<nsITransportSecurityInfo> tsi = do_QueryInterface(secInfo);
              if (tsi) tsi->GetErrorCode(&nss);
              if (!nss) nss = -(int32_t)((uint32_t)aStatus & 0xffffu);
              const char* name = PR_ErrorToName(nss);
              if (!JihadOverridableCertError(nss)) {
                mCertError = false;
                mCertHost.Truncate();
                mCertCert = nullptr;
                fprintf(stderr, "[jihad-bs] ssl: %s (%d) is not an error the engine lets a user "
                                "override — reporting a failed connection, not a certificate "
                                "question\n", name ? name : "?", (int)nss);
              } else {
                fprintf(stderr, "[jihad-bs] ssl: %s (%d) may be overridden — asking\n",
                        name ? name : "?", (int)nss);
              }
            }
          }
        }
      }
    }
    // Complete the load on the top-level DOCUMENT stop as well as window/network.
    // Waiting ONLY for STATE_IS_NETWORK means a single hanging subresource (an ad,
    // tracker, analytics beacon, or slow image that real sites are full of) keeps the
    // page "loading" forever: the isis UI's loading overlay never clears (it covers the
    // whole UI), the address-bar X never turns into refresh, and the card looks hung.
    // The top document STOP means the page itself is loaded and usable — signal done.
    // A redirect hop (NS_BINDING_REDIRECTED) or a cancelled load (NS_BINDING_ABORTED) is NOT the
    // end of the navigation — do NOT complete or clear mProgrammaticLoad on it, or the redirect
    // target's STATE_START is misread as a link click and re-driven into an abort/redirect loop.
    if (aStatus != kBindingRedirected && aStatus != kBindingAborted &&
        ((f & (STATE_IS_WINDOW | STATE_IS_NETWORK)) || (top && (f & STATE_IS_DOCUMENT)))) {
      mDone = true;
      // The command-initiated load has finished; any load that starts next
      // without a BeginLoad is a content-initiated (link) navigation.
      mProgrammaticLoad = false;
    }
  }
  return NS_OK;
}
// Aggregate load progress across the load group (bytes). Fed to the isis address-bar progress bar so
// a slow 512 MB-device load visibly advances instead of sitting at 0% — a frozen full-width bar reads
// as a crashed "loading screen" (the user's #1 complaint). Held to 1..99 here; 100 is emitted only on
// real completion (STATE_STOP) so the bar can't finish early. maxTotal is -1 when the total is unknown
// (no Content-Length) — keep the last value rather than snapping the bar around.
NS_IMETHODIMP PageChrome::OnProgressChange(nsIWebProgress*, nsIRequest*, int32_t, int32_t,
                                           int32_t curTotal, int32_t maxTotal) {
  if (maxTotal > 0 && curTotal >= 0) {
    int64_t pct = (int64_t)curTotal * 100 / maxTotal;
    if (pct < 1) pct = 1;
    if (pct > 99) pct = 99;
    if ((int32_t)pct > mProgressPct) mProgressPct = (int32_t)pct;   // monotonic (isis ignores decreases)
  }
  return NS_OK;
}
// The ONLY notification a same-document navigation produces. A fragment-only change
// (location.hash = ...), history.pushState and history.replaceState all move the document's
// URI without starting a load, so OnStateChange never fires and the daemon's completion
// boundary — the thing that normally emits msgTitleAndUrlChanged — never runs. Without this
// the card's address bar keeps the pre-change url, and about:preferences (which publishes an
// edited settings payload by rewriting its own fragment) can never reach the shell.
// Only SAME_DOCUMENT is recorded here: a cross-document location change is already covered by
// the load lifecycle, and emitting from both would double every ordinary navigation's report.
NS_IMETHODIMP PageChrome::OnLocationChange(nsIWebProgress*, nsIRequest*, nsIURI*, uint32_t aFlags) {
  if (aFlags & nsIWebProgressListener::LOCATION_CHANGE_SAME_DOCUMENT) mSameDocLocation = true;
  return NS_OK;
}
NS_IMETHODIMP PageChrome::OnStatusChange(nsIWebProgress*, nsIRequest*, nsresult, const char16_t*) { return NS_OK; }
NS_IMETHODIMP PageChrome::OnSecurityChange(nsIWebProgress*, nsIRequest*, uint32_t) { return NS_OK; }

// ── GoannaRenderPage ────────────────────────────────────────────────────────

// The engine's jihad_* entry points (offscreen render, popups, plugin pacing, NSS start-up)
// are declared in EngineCompat.h — the one list an engine update has to check.

// DEBUG ONLY: last-created page, target of DebugRunChromeJs (single-page embedding;
// the inject channel that calls it is compile-gated and off by default).
static GoannaRenderPage* sDebugLastPage = nullptr;

GoannaRenderPage::GoannaRenderPage(EngineHost& host)
  : mHost(host), mChrome(nullptr), mWindow(nullptr), mWidget(nullptr),
    mOffscreen(false), mWidth(0), mHeight(0),
    mEditorFocused(false), mEditorFocusDirty(false), mEditorFieldType(0) {}

GoannaRenderPage::~GoannaRenderPage() {
  SetSelectPopupEl(nullptr);   // release the held <select> before the engine tears down
  // Ordered teardown (Codex P1): stop navigation, remove the progress listener,
  // clear the container window, destroy the browser + base window, then release
  // the chrome and the native GTK window. All browser refs must be gone before
  // the engine's XRE_TermEmbedding runs.
  nsCOMPtr<nsIWebBrowser> wb = mChrome ? mChrome->mBrowser : nullptr;
  // Drop the engine focus/blur listener pair before the browser goes away — a focus event
  // delivered into a half-destroyed chrome would be a use-after-free (same ordered-teardown
  // rule as the progress listener below).
  if (mChrome && mChrome->mFocusListenTarget) {
    mChrome->mFocusListenTarget->RemoveEventListener(NS_LITERAL_STRING("focus"), mChrome, true);
    mChrome->mFocusListenTarget->RemoveEventListener(NS_LITERAL_STRING("blur"), mChrome, true);
    mChrome->mFocusListenTarget = nullptr;
  }
  if (wb) {
    nsCOMPtr<nsIWebNavigation> nav = do_QueryInterface(wb);
    if (nav) nav->Stop(nsIWebNavigation::STOP_ALL);
    nsCOMPtr<nsIWeakReference> weak =
      do_GetWeakReference(static_cast<nsIWebBrowserChrome*>(mChrome));
    if (weak) wb->RemoveWebBrowserListener(weak, NS_GET_IID(nsIWebProgressListener));
    wb->SetContainerWindow(nullptr);
    nsCOMPtr<nsIBaseWindow> bw = do_QueryInterface(wb);
    if (bw) bw->Destroy();
    mChrome->mBrowser = nullptr;
  }
  if (mChrome) { NS_RELEASE(mChrome); }   // release our ref
#ifndef JIHAD_OFFSCREEN_ONLY
  if (mWindow) { gtk_widget_destroy(mWindow); mWindow = nullptr; }
#endif
  if (mWidget) { jihad_offscreen_release(mWidget); mWidget = nullptr; }
  if (sDebugLastPage == this) sDebugLastPage = nullptr;
}

// T-509: the GPU path given up for the daemon's life (GoannaRenderPage::DisableGpu)
static bool sJihadGpuOff = false;

void GoannaRenderPage::DisableGpu(const char* why) {
  if (!mGpu) return;
  mGpu = false;
  sJihadGpuOff = true;
  mGpuFrameH = 0;
  fprintf(stderr, "[jihad-gpu] the GPU path is off for this daemon (%s): the software path renders from here\n", why ? why : "?");
}

bool GoannaRenderPage::Create(int width, int height) {
  mWidth = width; mHeight = height;
  mOffscreen = (getenv("JIHAD_OFFSCREEN") != nullptr);
#ifdef JIHAD_OFFSCREEN_ONLY
  mOffscreen = true;   // device build: no GTK on-screen fallback exists
#endif
  // T-502, the GPU compositor spike: the frame comes from the engine's in-process compositor
  // (jihad_offscreen_compose) instead of RenderDocument on the CPU. Needs the env in the
  // daemon's environment (with JIHAD_DISABLE_OMTC unset, MOZ_LAYERS_PREFER_OFFSCREEN=1) and a
  // libxul with the export; otherwise the software path, unchanged.
  mGpu = mOffscreen && getenv("JIHAD_GPU_COMPOSITOR") && jihad_offscreen_compose != nullptr && !sJihadGpuOff;
  if (getenv("JIHAD_GPU_COMPOSITOR")) {
    fprintf(stderr, "[jihad-gpu] daemon frame path: %s (jihad_offscreen_compose %s, OMTC %s%s)\n",
            mGpu ? "compositor" : "software",
            jihad_offscreen_compose ? "present" : "absent in this libxul",
            getenv("JIHAD_DISABLE_OMTC") ? "DISABLED by JIHAD_DISABLE_OMTC" : "on",
            sJihadGpuOff ? "; the GPU path was given up earlier" : "");
  }
  RefPtr<PageChrome> chrome = new PageChrome(width, height);

  nsCOMPtr<nsIWebBrowser> wb = mHost.CreateBrowser();
  if (!wb) return false;
  chrome->mBrowser = wb;
  wb->SetContainerWindow(static_cast<nsIWebBrowserChrome*>(chrome));

  nsCOMPtr<nsIBaseWindow> baseWin = do_QueryInterface(wb);
  if (!baseWin) return false;

  if (mOffscreen) {
    // Headless: a PuppetWidget backed by an in-memory DrawTarget. Passed as the
    // parent nsIWidget (2nd arg) so nsWebBrowser uses it directly as the docShell
    // widget — no native/GTK child widget is created.
    mWidget = jihad_offscreen_create(width, height);
    if (!mWidget) return false;
    if (NS_FAILED(baseWin->InitWindow(nullptr, mWidget, 0, 0, width, height))) return false;
  } else {
#ifndef JIHAD_OFFSCREEN_ONLY
    mWindow = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(mWindow), width, height);
    gtk_widget_realize(mWindow);
    if (NS_FAILED(baseWin->InitWindow(mWindow, nullptr, 0, 0, width, height))) return false;
#else
    return false;   // unreachable: mOffscreen forced true in device build
#endif
  }
  baseWin->Create();
  baseWin->SetVisibility(true);
  SetActive(true);   // see the header: an inactive docshell throttles the page's timers and frames
#ifndef JIHAD_OFFSCREEN_ONLY
  if (!mOffscreen) {
    gtk_widget_show_all(mWindow);
  }
#endif
  JIHAD_GTK_PUMP();

  nsCOMPtr<nsIWeakReference> weak = do_GetWeakReference(static_cast<nsIWebBrowserChrome*>(chrome));
  wb->AddWebBrowserListener(weak, NS_GET_IID(nsIWebProgressListener));

  mChrome = chrome.forget().take();   // GoannaRenderPage keeps a strong ref
  sDebugLastPage = this;              // DEBUG: DebugRunChromeJs target (inject channel)
  return true;
}

nsIWebBrowser* GoannaRenderPage::DebugWebBrowser() const {
  return mChrome ? mChrome->mBrowser.get() : nullptr;
}

// DEBUG ONLY — see the header comment. javascript: URL with the SYSTEM principal so it
// executes inside privileged chrome documents. LoadURIWithOptions is the only frozen-API
// entry that accepts a triggering principal; a void() expression does not navigate.
bool DebugRunChromeJs(const char* jsUrl) {
  GoannaRenderPage* page = sDebugLastPage;
  if (!page || !jsUrl) return false;
  nsIWebBrowser* wb = page->DebugWebBrowser();
  if (!wb) return false;
  nsCOMPtr<nsIWebNavigation> nav = do_QueryInterface(wb);
  if (!nav) return false;
  nsCOMPtr<nsIScriptSecurityManager> ssm =
    do_GetService("@mozilla.org/scriptsecuritymanager;1");
  if (!ssm) return false;
  nsCOMPtr<nsIPrincipal> system;
  if (NS_FAILED(ssm->GetSystemPrincipal(getter_AddRefs(system))) || !system) return false;
  NS_ConvertUTF8toUTF16 u(jsUrl);
  return NS_SUCCEEDED(engine_calls::LoadURI(nav, u.get(), nsIWebNavigation::LOAD_FLAGS_NONE,
                                            /* referrer */ nullptr, /* policy */ 0, system));
}

// DEBUG ONLY — see the header comment.
std::string DebugGetTitle() {
  GoannaRenderPage* page = sDebugLastPage;
  return page ? page->GetTitle() : std::string();
}

void DebugTarget(GoannaRenderPage* page) { if (page) sDebugLastPage = page; }


// Forward declarations (defined below) so Resize/SetZoom can resolve the content docShell.
static already_AddRefed<nsIDocShell> GetDocShell(nsIWebBrowser* wb);
static already_AddRefed<nsIDOMWindowUtils> GetWindowUtils(nsIWebBrowser* wb);

// DEBUG ONLY: click an element by id, at its own centre. Coordinates injected as raw
// numbers go through the daemon's zoom/scroll mapping, so on a zoomed page (about:addons
// gets a fit-zoom) they land somewhere else entirely — measured: an injected 365,31
// arrived at 466,40. This resolves the element itself and clicks its centre in the
// viewport CSS space ClickAt expects, so a test is independent of zoom and scroll.
std::string DebugElementText(const char* selector, int maxChars) {
  GoannaRenderPage* page = sDebugLastPage;
  if (!page || !selector) return std::string();
  nsIWebBrowser* wb = page->DebugWebBrowser();
  if (!wb) return std::string();
  nsCOMPtr<nsIDocShell> ds = GetDocShell(wb);
  if (!ds) return std::string();
  nsCOMPtr<nsIContentViewer> cv; ds->GetContentViewer(getter_AddRefs(cv));
  if (!cv) return std::string();
  nsCOMPtr<nsIDOMDocument> doc; cv->GetDOMDocument(getter_AddRefs(doc));
  if (!doc) return std::string();
  nsCOMPtr<nsIDOMElement> el;
  doc->QuerySelector(NS_ConvertUTF8toUTF16(selector), getter_AddRefs(el));
  if (!el) return std::string("(no element)");
  nsCOMPtr<nsIDOMNode> node = do_QueryInterface(el);
  if (!node) return std::string("(no node)");
  nsAutoString text;
  node->GetTextContent(text);
  NS_ConvertUTF16toUTF8 utf8(text);
  std::string out(utf8.get());
  // Collapse whitespace: generated chrome pages are full of layout newlines that would
  // otherwise turn one readback into dozens of log lines.
  std::string flat; bool sp = false;
  for (char c : out) {
    if (c == '\n' || c == '\r' || c == '\t' || c == ' ') { if (!sp) { flat += ' '; sp = true; } }
    else { flat += c; sp = false; }
  }
  if (maxChars > 0 && (int)flat.size() > maxChars) flat.resize(maxChars);
  return flat;
}

// See GoannaRenderPage.h. Writes a pref from the daemon, which is where it has to happen —
// a `jsurl` probe cannot, because `Components` is not exposed in a content scope even under
// the system principal.
bool DebugSetPref(const char* name, char type, const char* value) {
  if (!name || !value) return false;
  nsCOMPtr<nsIPrefBranch> pb = do_GetService("@mozilla.org/preferences-service;1");
  if (!pb) return false;
  switch (type) {
    case 'b': return NS_SUCCEEDED(pb->SetBoolPref(name, atoi(value) != 0 ||
                                                        !strcasecmp(value, "true")));
    case 'i': return NS_SUCCEEDED(pb->SetIntPref(name, atoi(value)));
    case 's': return NS_SUCCEEDED(pb->SetCharPref(name, value));
    default:  return false;
  }
}

std::string DebugGetPref(const char* name, char type) {
  if (!name) return std::string();
  nsCOMPtr<nsIPrefBranch> pb = do_GetService("@mozilla.org/preferences-service;1");
  if (!pb) return std::string();
  char buf[64];
  switch (type) {
    case 'b': { bool b = false;
                if (NS_FAILED(pb->GetBoolPref(name, &b))) return std::string();
                return std::string(b ? "true" : "false"); }
    case 'i': { int32_t i = 0;
                if (NS_FAILED(pb->GetIntPref(name, &i))) return std::string();
                snprintf(buf, sizeof buf, "%d", (int)i); return std::string(buf); }
    case 's': { // GetCharPref hands back a moz_xmalloc'd buffer the caller owns — freed here,
                // same as GetChromeSettings below.
                char* v = nullptr;
                if (NS_FAILED(pb->GetCharPref(name, &v)) || !v) return std::string();
                std::string out(v); free(v); return out; }
    default:  return std::string();
  }
}

// See GoannaRenderPage.h. The NAC walk that answers "did the XBL binding attach", done in C++
// because nsIDOMDocumentXBL is not reachable from page script in this embedding.
std::string DebugAnonNodes(const char* selector) {
  GoannaRenderPage* page = sDebugLastPage;
  if (!page || !selector) return std::string("(no page)");
  nsIWebBrowser* wb = page->DebugWebBrowser();
  if (!wb) return std::string("(no browser)");
  nsCOMPtr<nsIDocShell> ds = GetDocShell(wb);
  if (!ds) return std::string("(no docshell)");
  nsCOMPtr<nsIContentViewer> cv; ds->GetContentViewer(getter_AddRefs(cv));
  if (!cv) return std::string("(no viewer)");
  nsCOMPtr<nsIDOMDocument> doc; cv->GetDOMDocument(getter_AddRefs(doc));
  if (!doc) return std::string("(no document)");
  nsCOMPtr<nsIDOMElement> el;
  doc->QuerySelector(NS_ConvertUTF8toUTF16(selector), getter_AddRefs(el));
  if (!el) return std::string("?");                      // no such element — not "no binding"
  nsCOMPtr<nsIDOMDocumentXBL> xbl = do_QueryInterface(doc);
  if (!xbl) return std::string("(no nsIDOMDocumentXBL)");
  // GetAnonymousNodes returns only XBL-bound anonymous content. `<video controls>` controls are
  // NOT that: nsVideoFrame creates a <xul:videocontrols> as NATIVE anonymous content and the XBL
  // binding attaches to THAT child, so asking the <video> for XBL anonymous nodes returns null
  // BY CONSTRUCTION, whether or not the controls exist. That is still true and the `xbl=` half
  // below still reports it honestly.
  //
  // WHAT WAS REMOVED HERE, AND WHY — it manufactured a false negative that was published as a
  // finding. The previous line asked GetAnonymousElementByAttribute(<video>, "anonid",
  // "controlBar") and reported the null as `NAC:controlBar absent`, which read as "the binding
  // did not attach". That call could NEVER have returned non-null, for two independent reasons,
  // both read out of this tree rather than inferred:
  //   1. THE ACCESSOR IS HOST-SCOPED, not a subtree search. nsDocument::
  //      GetAnonymousElementByAttribute goes straight to BindingManager()->GetAnonymousNodesFor
  //      (nsDocument.cpp:5848), which is GetBindingWithContent(elem)->GetAnonymousNodeList()
  //      (nsBindingManager.cpp:250-254) — the XBL binding on the element you PASS. A <video>
  //      never has one. videocontrols.xml's own init() shows the intended call:
  //      getAnonymousElementByAttribute(binding, ...) where `binding` IS the <xul:videocontrols>
  //      element (videocontrols.xml:1540-1553). So it bottoms out in the same function as
  //      GetAnonymousNodes below and the two can never disagree — which is exactly what the
  //      device run showed, and was misread as two accessors agreeing.
  //   2. THERE IS NO anonid="controlBar" IN THIS UXP AT ALL. The control strip is
  //      <hbox class="controlBar"> (videocontrols.xml:225); the only anonids in that file are the
  //      six error labels and volumeForeground. The binding finds its own parts by CLASS.
  // A screenshot later overturned the conclusion (videocontrols drew its own error overlay), so
  // the cost was a wrong verdict rather than a wrong decision. Do not reintroduce the query.
  //
  // WHAT REPLACES IT: inIDOMUtils::getChildrenForNode(node, /*anon*/ true), which is
  // nsIContent::GetChildren(eAllChildren) — flattened XBL children AND native anonymous children
  // (inDOMUtils.cpp:192-214, nsIContent.h:117-128). Two levels answer the question without
  // naming videocontrols at all: level 1 is the element's own NAC, level 2 is each NAC child's
  // flattened children, which are non-empty ONLY if an XBL binding attached to that child (a
  // frame-created <xul:videocontrols> has no explicit children, ever). Reported as `name[n]`.
  nsCOMPtr<inIDOMUtils> du = do_GetService(IN_DOMUTILS_CONTRACTID);
  std::string nac;
  if (!du) {
    nac = "NAC:(no inIDOMUtils)";
  } else {
    nsCOMPtr<nsIDOMNode> host = do_QueryInterface(el);
    nsCOMPtr<nsIDOMNodeList> nacKids;
    du->GetChildrenForNode(host, true, getter_AddRefs(nacKids));
    uint32_t nn = 0; if (nacKids) nacKids->GetLength(&nn);
    char nbuf[32]; snprintf(nbuf, sizeof nbuf, "NAC:%u", (unsigned)nn);
    nac = nbuf;
    for (uint32_t i = 0; i < nn && i < 6; ++i) {
      nsCOMPtr<nsIDOMNode> kid; nacKids->Item(i, getter_AddRefs(kid));
      if (!kid) continue;
      nsAutoString nm; kid->GetNodeName(nm);
      nac += (i ? "," : " ");
      nac += NS_ConvertUTF16toUTF8(nm).get();
      nsCOMPtr<nsIDOMNodeList> sub;
      du->GetChildrenForNode(kid, true, getter_AddRefs(sub));
      uint32_t sn = 0; if (sub) sub->GetLength(&sn);
      snprintf(nbuf, sizeof nbuf, "[%u]", (unsigned)sn);
      nac += nbuf;
    }
  }

  nsCOMPtr<nsIDOMNodeList> kids;
  nsresult rv = xbl->GetAnonymousNodes(el, getter_AddRefs(kids));
  if (NS_FAILED(rv)) return nac + " | xbl=(getAnonymousNodes failed)";
  if (!kids)         return nac + " | xbl=(null list — expected for frame-created NAC)";
  uint32_t n = 0; kids->GetLength(&n);
  char head[48]; snprintf(head, sizeof head, " | xbl=%u", (unsigned)n);
  std::string out(nac); out += head;
  // Name the first few so "it attached" can be told from "it attached the WRONG thing".
  for (uint32_t i = 0; i < n && i < 4; ++i) {
    nsCOMPtr<nsIDOMNode> kid; kids->Item(i, getter_AddRefs(kid));
    if (!kid) continue;
    nsAutoString nm; kid->GetNodeName(nm);
    out += (i ? ", " : ": ");
    out += NS_ConvertUTF16toUTF8(nm).get();
    nsCOMPtr<nsIDOMElement> kel = do_QueryInterface(kid);
    if (kel) {
      nsAutoString anonid;
      kel->GetAttribute(NS_LITERAL_STRING("anonid"), anonid);
      if (!anonid.IsEmpty()) { out += "#"; out += NS_ConvertUTF16toUTF8(anonid).get(); }
    }
  }
  return out;
}

bool DebugClickElementAt(const char* elementId, int dx, int dy, int clickCount) {
  GoannaRenderPage* page = sDebugLastPage;
  if (!page || !elementId) return false;
  std::string r = DebugElementRect(elementId);
  int x = 0, y = 0, w = 0, h = 0;
  // "<name> X,Y WxH center=CX,CY" — take the ORIGIN, not the centre.
  const char* sp = strstr(r.c_str(), "rect=");
  if (!sp || sscanf(sp + 5, "%d,%d %dx%d", &x, &y, &w, &h) != 4) return false;
  fprintf(stderr, "[jihad-bs] debug click%s %s at viewport %d,%d (origin %d,%d + %d,%d)\n",
          clickCount > 1 ? "x2" : "", elementId, x + dx, y + dy, x, y, dx, dy);
  page->ClickAt(x + dx, y + dy, clickCount);
  return true;
}

bool DebugClickElement(const char* elementId, int clickCount) {
  GoannaRenderPage* page = sDebugLastPage;
  if (!page || !elementId) return false;
  std::string r = DebugElementRect(elementId);
  int cx = 0, cy = 0;
  const char* c = strstr(r.c_str(), "center=");
  if (!c || sscanf(c, "center=%d,%d", &cx, &cy) != 2) return false;
  fprintf(stderr, "[jihad-bs] debug click%s %s at viewport %d,%d\n",
          clickCount > 1 ? "x2" : "", elementId, cx, cy);
  // clickCount matters for XUL: a tree row TOGGLES a boolean pref on double-click
  // (config.js onTreeDblClick), which single clicks only select.
  page->ClickAt(cx, cy, clickCount);
  return true;
}

// DEBUG ONLY: enable/disable an installed add-on by id, so a test can prove that disabling
// an extension stops its effect (cavekit-addons-extensions.md R4) without a chrome UI to
// click. Runs against the AddonManager through the frozen script surface: the add-on
// manager is JS, so this goes through a privileged sandbox rather than XPCOM directly.
bool DebugSetAddonEnabled(const char* addonId, bool enable) {
  if (!addonId) return false;
  nsCOMPtr<nsIScriptSecurityManager> ssm =
    do_GetService("@mozilla.org/scriptsecuritymanager;1");
  if (!ssm) return false;
  fprintf(stderr, "[jihad-bs] debug addon %s -> %s\n", addonId, enable ? "enable" : "disable");
  // AddonManager.getAddonByID is async; the callback flips userDisabled. A bootstrapped
  // add-on's shutdown()/startup() then runs immediately, which is the observable part.
  std::string js = std::string("javascript:void(function(){")
    + "Components.utils.import('resource://gre/modules/AddonManager.jsm');"
    + "AddonManager.getAddonByID('" + addonId + "', function(a){"
    + "  if (a) { a.userDisabled = " + (enable ? "false" : "true") + "; }"
    + "  Components.utils.reportError('[JIHAD-ADDON] ' + (a ? ('"
    + (enable ? "enabled" : "disabled") + " ' + a.name) : 'not found'));"
    + "});}())";
  return DebugRunChromeJs(js.c_str());
}

// DEBUG ONLY: write a persistent cookie, and count the persistent cookies currently stored.
// Exists to test PERSISTENCE (browser-services R2) without depending on a website that
// happens to set one: `cookie set` then a daemon restart then `cookie count` answers the
// question directly. Uses the cookie manager, i.e. the same store cookies.sqlite backs.
bool DebugCookieSet(const char* host, const char* name, const char* value) {
  if (!host || !name || !value) return false;
  // Via the cookie SERVICE, exactly as an HTTP response would set it — not the cookie
  // manager's AddNative, whose NeckoOriginAttributes constructor is not exported to the
  // frozen SDK (it links against internal-API-only symbols). This also exercises the
  // realistic path: URI in, Set-Cookie header semantics, engine decides persistence.
  nsCOMPtr<nsICookieService> cs = do_GetService("@mozilla.org/cookieService;1");
  nsCOMPtr<nsIIOService> ios = do_GetService("@mozilla.org/network/io-service;1");
  if (!cs || !ios) { fprintf(stderr, "[jihad-bs] cookie: no cookie service\n"); return false; }
  nsCOMPtr<nsIURI> uri;
  nsAutoCString spec("http://"); spec.Append(host); spec.Append("/");
  if (NS_FAILED(ios->NewURI(spec, nullptr, nullptr, getter_AddRefs(uri))) || !uri) return false;
  // A year-long Max-Age, so the engine MUST write it to disk for it to survive a restart.
  nsAutoCString ck(name); ck.Append("="); ck.Append(value);
  ck.Append("; path=/; max-age=31536000");
  // A CHANNEL is required, not optional: nsCookieService derives the origin attributes and
  // the third-party decision from it and dereferences it without a null check. Passing
  // nullptr here SIGSEGVs the daemon at address 0 — measured on device, and it is what made
  // an earlier desktop run of this probe silently produce nothing (the daemon had died).
  nsCOMPtr<nsIScriptSecurityManager> ssm =
    do_GetService("@mozilla.org/scriptsecuritymanager;1");
  nsCOMPtr<nsIPrincipal> systemPrincipal;
  if (ssm) ssm->GetSystemPrincipal(getter_AddRefs(systemPrincipal));
  nsCOMPtr<nsIChannel> channel;
  if (systemPrincipal) {
    ios->NewChannelFromURI2(uri, nullptr, systemPrincipal, systemPrincipal,
                            nsILoadInfo::SEC_ALLOW_CROSS_ORIGIN_DATA_INHERITS,
                            nsIContentPolicy::TYPE_OTHER, getter_AddRefs(channel));
  }
  if (!channel) {
    fprintf(stderr, "[jihad-bs] cookie: could not build a channel — refusing to call the "
                    "cookie service with a null one (it would crash)\n");
    return false;
  }
  nsresult rv = cs->SetCookieString(uri, nullptr, ck.get(), channel);
  fprintf(stderr, "[jihad-bs] cookie set %s %s=%s rv=0x%x\n", host, name, value, (unsigned)rv);
  return NS_SUCCEEDED(rv);
}

int DebugCookieCount() {
  nsCOMPtr<nsICookieManager> cm = do_GetService("@mozilla.org/cookiemanager;1");
  if (!cm) return -1;
  nsCOMPtr<nsISimpleEnumerator> e;
  if (NS_FAILED(cm->GetEnumerator(getter_AddRefs(e))) || !e) return -1;
  int n = 0; bool more = false;
  while (NS_SUCCEEDED(e->HasMoreElements(&more)) && more) {
    nsCOMPtr<nsISupports> s2; e->GetNext(getter_AddRefs(s2));
    nsCOMPtr<nsICookie2> c = do_QueryInterface(s2);
    if (c) {
      nsAutoCString h, nm; c->GetHost(h); c->GetName(nm);
      fprintf(stderr, "[jihad-bs] cookie: %s %s\n", h.get(), nm.get());
      ++n;
    }
  }
  return n;
}

// The first element at or under `node` (native anonymous content and XBL-flattened children
// included, depth-first, eight levels) whose anonid or one of whose class tokens equals `want`.
static already_AddRefed<nsIDOMElement> FindAnonPart(inIDOMUtils* du, nsIDOMNode* node, const nsAString& want, int depth) {
  if (!du || !node || depth > 8) return nullptr;
  nsCOMPtr<nsIDOMNodeList> kids;
  du->GetChildrenForNode(node, true, getter_AddRefs(kids));
  uint32_t n = 0; if (kids) kids->GetLength(&n);
  for (uint32_t i = 0; i < n; ++i) {
    nsCOMPtr<nsIDOMNode> kid; kids->Item(i, getter_AddRefs(kid));
    nsCOMPtr<nsIDOMElement> kel = do_QueryInterface(kid);
    if (!kel) continue;
    nsAutoString v;
    kel->GetAttribute(NS_LITERAL_STRING("anonid"), v);
    if (v.Equals(want)) return kel.forget();
    kel->GetAttribute(NS_LITERAL_STRING("class"), v);
    if (!v.IsEmpty()) {
      nsString cls(v);
      const char16_t* p = cls.get(); uint32_t len = cls.Length(), a = 0;
      while (a < len) {
        while (a < len && (p[a] == ' ' || p[a] == '\t' || p[a] == '\n')) ++a;
        uint32_t b = a;
        while (b < len && !(p[b] == ' ' || p[b] == '\t' || p[b] == '\n')) ++b;
        if (b > a && Substring(cls, a, b - a).Equals(want)) return kel.forget();
        a = b;
      }
    }
    nsCOMPtr<nsIDOMElement> found = FindAnonPart(du, kid, want, depth + 1);
    if (found) return found.forget();
  }
  return nullptr;
}

std::string DebugElementRect(const char* elementId) {
  GoannaRenderPage* page = sDebugLastPage;
  if (!page || !elementId) return std::string();
  nsIWebBrowser* wb = page->DebugWebBrowser();
  if (!wb) return std::string();
  nsCOMPtr<nsIDocShell> ds = GetDocShell(wb);
  if (!ds) return std::string();
  nsCOMPtr<nsIContentViewer> cv; ds->GetContentViewer(getter_AddRefs(cv));
  if (!cv) return std::string();
  nsCOMPtr<nsIDOMDocument> doc; cv->GetDOMDocument(getter_AddRefs(doc));
  if (!doc) return std::string();
  // Three lookup forms. Plain ids cover content pages, but the chrome UI this has to be
  // able to drive keeps its controls in two places an id cannot reach:
  //   <id>                     getElementById
  //   sel:<css>                querySelector — for XUL nodes keyed by attribute rather
  //                            than id, e.g. an about:addons row is
  //                            `richlistitem[value="<addon id>"]` (extensions.js:1428)
  //   anon:<css>|<anonid>      the row's own buttons (enable/disable/remove) live in XBL
  //                            ANONYMOUS content, so they are invisible to both of the
  //                            above; resolve the host, then its anonid child.
  // This exists because `jsurl` — the other way into chrome — does NOT execute in a
  // chrome document: LoadURIWithOptions returns NS_OK, so the inject line prints ok=1,
  // and nothing runs. Measured 2026-08-04 against about:addons (a javascript: URL setting
  // document.title, then reportError, then a gViewController call: no effect, no error,
  // no console output). Clicking the real control is therefore the ONLY way to exercise
  // this UI from here — which is also the more honest test.
  nsCOMPtr<nsIDOMElement> el;
  if (strncmp(elementId, "anon:", 5) == 0) {
    const char* rest = elementId + 5;
    const char* bar = strchr(rest, '|');
    if (!bar) return std::string("(anon: needs <css>|<anonid>)");
    nsCOMPtr<nsIDOMElement> host;
    std::string hostSel(rest, bar - rest);
    doc->QuerySelector(NS_ConvertUTF8toUTF16(hostSel.c_str()), getter_AddRefs(host));
    // a bare id as the host (media-controls.test wrote `anon:v|controlBar`, and `v` as a selector
    // is a <v> tag: 102 "(no host)" answers in a round before anyone read them, 2026-11-08)
    if (!host) doc->GetElementById(NS_ConvertUTF8toUTF16(hostSel.c_str()), getter_AddRefs(host));
    if (!host) return std::string("(no host)");
    nsCOMPtr<nsIDOMDocumentXBL> xbl = do_QueryInterface(doc);
    if (!xbl) return std::string("(no xbl)");
    NS_ConvertUTF8toUTF16 want(bar + 1);
    xbl->GetAnonymousElementByAttribute(host, NS_LITERAL_STRING("anonid"), want, getter_AddRefs(el));
    // Not an XBL part of the host itself: walk EVERYTHING under it that a selector cannot reach —
    // native anonymous content and the flattened children of bindings on it — through
    // inIDOMUtils::getChildrenForNode(node, true) (the walk DebugAnonNodes uses), and take the first
    // element whose anonid OR class token is the name. A <video controls>'s bar is the second kind:
    // nsVideoFrame makes a <videocontrols> as native anonymous content, the binding attaches to that,
    // and this UXP's videocontrols.xml names its parts by CLASS (controlBar, muteButton, scrubber,
    // volumeControl; the only anonids are the error labels and volumeForeground). The former walk
    // here asked GetAnonymousNodes(<video>) for the levels below — null by construction (see above),
    // so media-controls.test read "no element" for a bar that stood (2026-11-08).
    if (!el) {
      nsCOMPtr<inIDOMUtils> du = do_GetService(IN_DOMUTILS_CONTRACTID);
      if (!du) return std::string("(no inIDOMUtils)");
      nsCOMPtr<nsIDOMNode> hostNode = do_QueryInterface(host);
      el = FindAnonPart(du, hostNode, want, 0);
    }
  } else if (strncmp(elementId, "sel:", 4) == 0) {
    doc->QuerySelector(NS_ConvertUTF8toUTF16(elementId + 4), getter_AddRefs(el));
  } else {
    doc->GetElementById(NS_ConvertUTF8toUTF16(elementId), getter_AddRefs(el));
  }
  if (!el) return std::string("(no element)");
  nsCOMPtr<nsIDOMClientRect> r;
  el->GetBoundingClientRect(getter_AddRefs(r));
  if (!r) return std::string("(no rect)");
  float x = 0, y = 0, w = 0, h = 0;
  r->GetLeft(&x); r->GetTop(&y); r->GetWidth(&w); r->GetHeight(&h);
  char buf[200];
  // Both geometry tokens are LABELLED because the "name" is now a selector that can itself
  // contain spaces (`sel:#configTree treechildren`) — a positional parse of this line breaks
  // on exactly the selectors that need it most. T-527: and the engine's scroll the viewport rect
  // is relative to (scroll=; the document's point is rect + scroll), for a finger's tap
  int esx = 0, esy = 0;
  page->GetScrollXY(&esx, &esy, false);
  snprintf(buf, sizeof buf, "%s scroll=%d,%d rect=%d,%d %dx%d center=%d,%d", elementId, esx, esy,
           (int)(x + 0.5f), (int)(y + 0.5f), (int)(w + 0.5f), (int)(h + 0.5f),
           (int)(x + w / 2 + 0.5f), (int)(y + h / 2 + 0.5f));
  return std::string(buf);
}

// T-499 (2026-10-16): the layout viewport apart from the card. The card stays mWidth x mHeight (the
// buffer, the pan arithmetic, the fit-zoom); only the engine's window — the thing innerWidth, vw
// and position:fixed are measured against — is set to the page's overflow width, and the height
// to what the card shows at that fit (card height / zoom). Measured need: DuckDuckGo lays out
// 1000 px wide in a 768 window and parks its slide-out menu at innerWidth + 4, which the card's
// fit-zoom of the whole 1000 px then shows; at a 1000-px layout viewport the menu parks at 1004.
bool GoannaRenderPage::SetLayoutSize(int width, int height) {
  if (!mChrome) return false;
  if (width <= 0 || height <= 0 || width > 8192 || height > 8192) return false;
  if (width == mLayoutW && height == mLayoutH) return true;
  mLayoutW = width; mLayoutH = height;
  if (mOffscreen) jihad_offscreen_resize(mWidget, width, height);
  nsCOMPtr<nsIBaseWindow> bw = do_QueryInterface(mChrome->mBrowser);
  if (bw) bw->SetPositionAndSize(0, 0, width, height, nsIBaseWindow::eRepaint);
  // the reflow at the new size, as Resize() does it (the headless widget's resize does not reach
  // the presShell by itself; engine_calls::ResizeReflow works in device px = CSS px here)
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (ds) {
    nsCOMPtr<nsIPresShell> ps = ds->GetPresShell();
    if (ps) engine_calls::ResizeReflow(ps.get(), width, height);
  }
  JIHAD_GTK_PUMP();
  fprintf(stderr, "[jihad-bs] layout viewport %dx%d (card %dx%d)\n", width, height, mWidth, mHeight);
  return true;
}

// T-499: the engine's window back to the card's size, as Resize() leaves it (a new document decides
// its own layout viewport)
void GoannaRenderPage::ResetLayoutSize() {
  if (!mChrome || !mLayoutW) return;
  mLayoutW = mLayoutH = 0;
  if (mOffscreen) jihad_offscreen_resize(mWidget, mWidth, mHeight);
  nsCOMPtr<nsIBaseWindow> bw = do_QueryInterface(mChrome->mBrowser);
  if (bw) bw->SetPositionAndSize(0, 0, mWidth, mHeight, nsIBaseWindow::eRepaint);
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (ds) {
    nsCOMPtr<nsIPresShell> ps = ds->GetPresShell();
    if (ps) engine_calls::ResizeReflow(ps.get(), mWidth, mHeight);
  }
  JIHAD_GTK_PUMP();
  fprintf(stderr, "[jihad-bs] layout viewport back to the card %dx%d (a new document)\n", mWidth, mHeight);
}

static nsCOMPtr<nsIDOMDocument> ShownDocument(PageChrome* chrome) {
  nsCOMPtr<nsIDOMDocument> doc;
  if (!chrome) return doc;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(chrome->mBrowser);
  if (!ds) return doc;
  nsCOMPtr<nsIContentViewer> cv; ds->GetContentViewer(getter_AddRefs(cv));
  if (cv) cv->GetDOMDocument(getter_AddRefs(doc));
  return doc;
}

// The current inner window's id: one per document, never reused (a document's address can be, once
// it is freed: Codex 2026-10-24)
uint64_t GoannaRenderPage::DocumentKey() const {
  if (!mChrome) return 0;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  uint64_t id = 0;
  if (!u || NS_FAILED(u->GetCurrentInnerWindowID(&id))) return 0;
  return id;
}

// T-499: the shown document is parsed (readyState past "loading"): its <meta name=viewport>, if it
// has one, has been seen. Before that the engine lays a document out at its 980-px desktop width,
// as if it declared none.
bool GoannaRenderPage::DocumentParsed() const {
  nsCOMPtr<nsIDOMDocument> doc = ShownDocument(mChrome);
  nsAutoString rs;
  return doc && NS_SUCCEEDED(doc->GetReadyState(rs)) && !rs.IsEmpty() && !rs.EqualsLiteral("loading");
}

bool GoannaRenderPage::Resize(int width, int height) {
  if (!mChrome) return false;
  if ((mOffscreen && !mWidget) || (!mOffscreen && !mWindow)) return false;
  if (width <= 0 || height <= 0 || width > 8192 || height > 8192) return false;
  // T-569: the card's own size sent again moves nothing. The forced reflow below put the page's visible
  // area back at the card's size, and a page's declared viewport went with it: on Mochi, whose card
  // sends its size on every layout pass, desktop Wikipedia (width=1120) fell from 1120 to 768 wide
  // seconds after its load, and from the fit zoom to 1.0.
  if (width == mWidth && height == mHeight) return true;
  // T-499: a new card size starts from a layout viewport equal to it; the card's own size sent again
  // keeps the page's (the adapter sends the size on every NPAPI SetWindow, the same size included,
  // and each put the engine back at the card's width: DuckDuckGo read innerWidth 768 again)
  // A followed layout width (T-499: the page laid out as wide as its content) survives a change of
  // HEIGHT alone — the keyboard's resize. It used to go with any change: a fit-zoomed page with no
  // viewport tag re-flowed to the card's width when the keyboard rose, and stayed there at zoom 1.0
  // after it hid (jihad-frame-field.html by finger 2026-10-25: 0.78 → 1.0, the field moved 88 px).
  // A change of width (rotation) still starts the layout from the card's size.
  if (width != mWidth && mLayoutW) { mLayoutW = mLayoutH = 0; }
  else if (height != mHeight && mLayoutW && mWidth > 0) {
    mLayoutH = (int)((int64_t)height * mLayoutW / mWidth);
    fprintf(stderr, "[jihad-bs] layout viewport kept %dx%d across the height change (card %dx%d)\n",
            mLayoutW, mLayoutH, width, height);
  }
  mWidth = width; mHeight = height;
  mChrome->mW = width; mChrome->mH = height;   // keep GetDimensions() consistent
  const int ew = mLayoutW ? mLayoutW : width, eh = mLayoutW ? mLayoutH : height;   // the engine's window
  if (mOffscreen) {
    jihad_offscreen_resize(mWidget, ew, eh);
  } else {
#ifndef JIHAD_OFFSCREEN_ONLY
    gtk_widget_set_size_request(mWindow, width, height);
    gtk_window_resize(GTK_WINDOW(mWindow), width, height);
#endif
  }
  // Resize the embedded surface; eRepaint invalidates so the page reflows to the
  // new viewport (100vw/100vh content follows the new size).
  nsCOMPtr<nsIBaseWindow> bw = do_QueryInterface(mChrome->mBrowser);
  if (bw) bw->SetPositionAndSize(0, 0, ew, eh, nsIBaseWindow::eRepaint);
  // Force the document to actually REFLOW at the new size. In this headless embedding
  // the widget/baseWindow resize does not propagate to a presShell resize-reflow (there
  // is no nsView listener wired up), so after a rotate the page stayed laid out at the
  // initial (portrait) width: GetContentSize kept returning 768 while the window was
  // 1024, and the adapter zoom-fit to 1024/768 = 1.333 and garbled the composite.
  // ResizeReflowIgnoreOverride sets the presContext visible area to the new size so the
  // content (and a width=device-width viewport) tracks the window in both orientations.
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (ds) {
    nsCOMPtr<nsIPresShell> ps = ds->GetPresShell();
    if (ps) {
      // ResizeReflow wants app units. AppUnitsPerCSSPixel is the constant 60, and the
      // devicePixelRatio is pinned to 1 (layout.css.devPixelsPerPx), so 1 device px ==
      // 1 CSS px == 60 app units. (nsPresContext.h can't be included here -- it drags in
      // internal string headers unusable from the frozen-API daemon.)
      // T-569: a page that declares its viewport is laid out at that, whatever the card's size: the
      // reflow at the card's own took desktop Wikipedia (width=1120) from 1120 to 768 wide when the
      // keyboard rose, and it stayed there at zoom 1.0 after the keyboard went (by finger 2026-11-05).
      int rw = ew, rh = eh;
      if (!mLayoutW) {
        double is = 1.0, mn = 1.0, mx = 1.0; int vw = 0, vh = 0; bool us = true;
        if (GetViewport(&is, &mn, &mx, &vw, &vh, &us) && vw > 0 && vh > 0) { rw = vw; rh = vh; }
      }
      engine_calls::ResizeReflow(ps.get(), rw, rh);
    }
  }
  JIHAD_GTK_PUMP();
  return true;
}

static already_AddRefed<nsIDOMWindowUtils> GetWindowUtils(nsIWebBrowser* wb);
static already_AddRefed<nsIDocShell> GetDocShell(nsIWebBrowser* wb);

void GoannaRenderPage::ScrollTo(int x, int y) {
  if (!mChrome) return;
  // Scroll the viewport through the DOM, natively: scrollLeft/scrollTop on the element that
  // carries the viewport's scroll (the root element; <body> in a quirks-mode document). This used
  // to be ONLY the javascript: URL below, and that never runs in a chrome document nor with
  // script switched off, so on about:preferences / about:addons / about:config — and on every
  // page once the user disabled JavaScript — the engine stayed at 0,0 however far the card had
  // panned. The picture still moved (the adapter pans its own buffer) but every tap below the
  // first screenful was hit-tested against the unscrolled viewport and landed on nothing: measured
  // 2026-10-01 in the Mochi card (655 px window), `scroll 0 400` left a field's rect at y=767 and
  // the tap on it resolved to `<null>`. It is also one DOM call instead of a URL load per pan step.
  {
    nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
    nsCOMPtr<nsIContentViewer> cv; if (ds) ds->GetContentViewer(getter_AddRefs(cv));
    nsCOMPtr<nsIDOMDocument> doc; if (cv) cv->GetDOMDocument(getter_AddRefs(doc));
    nsCOMPtr<nsIDOMElement> target;
    if (doc) {
      doc->GetDocumentElement(getter_AddRefs(target));
      nsAutoString mode; doc->GetCompatMode(mode);
      if (mode.EqualsLiteral("BackCompat")) {
        nsCOMPtr<nsIDOMHTMLDocument> hdoc = do_QueryInterface(doc);
        nsCOMPtr<nsIDOMHTMLElement> body; if (hdoc) hdoc->GetBody(getter_AddRefs(body));
        nsCOMPtr<nsIDOMElement> b = do_QueryInterface(body);
        if (b) target = b;
      }
    }
    if (target && NS_SUCCEEDED(target->SetScrollLeft(x)) && NS_SUCCEEDED(target->SetScrollTop(y)))
      return;
  }
  // Fallback (no document element yet): a javascript: URL runs in the page's context without
  // navigating (window.scrollTo returns undefined, so the load is not replaced).
  nsCOMPtr<nsIWebNavigation> nav = do_QueryInterface(mChrome->mBrowser);
  if (!nav) return;
  char js[96];
  snprintf(js, sizeof js, "javascript:void(window.scrollTo(%d,%d))", x, y);
  NS_ConvertUTF8toUTF16 u(js);
  mChrome->mProgrammaticLoad = true;   // internal nav: never a link-click (Codex P1)
  engine_calls::LoadURIPlain(nav, u.get(), nsIWebNavigation::LOAD_FLAGS_NONE);
}

void GoannaRenderPage::ForgetFind() {
  mLastFind.clear();
  if (mChrome) mChrome->mLastFindFrame = nullptr;
}

bool GoannaRenderPage::Find(const char* text, bool forward) {
  if (!mChrome || !text) return false;
  nsCOMPtr<nsIInterfaceRequestor> ir = do_QueryInterface(mChrome->mBrowser);
  if (!ir) return false;
  nsCOMPtr<nsIWebBrowserFind> finder;
  ir->GetInterface(NS_GET_IID(nsIWebBrowserFind), getter_AddRefs(finder));
  if (!finder) return false;
  nsCOMPtr<nsIWebBrowserFocus> focus = do_QueryInterface(mChrome->mBrowser);
  if (focus) {
    focus->Activate();
    nsCOMPtr<mozIDOMWindowProxy> win;
    mChrome->mBrowser->GetContentDOMWindow(getter_AddRefs(win));
    if (win) focus->SetFocusedWindow(win);
  }
  const bool step = mLastFind == text;   // the same word again: Next or Prev
  // Another word (the next letter of a find as you type) starts where the last match starts, so the
  // match grows where it stands; the same word again is "next". And past the last match it goes round.
  // By finger 2026-11-05, Mochi, a page with the word twice: 'ze' found the first, 'zeb' the second,
  // 'zebr' looked after that one and said none, and the word was on the page.
  if (mLastFind != text) {
    mLastFind = text;
    // the frame the last match is in has the selection (a match in a frame: review 2026-11-06); a match
    // in a text control keeps its own, and the next letter goes on to the next match there
    nsCOMPtr<nsIInterfaceRequestor> dsr;
    nsCOMPtr<nsIWebBrowserFindInFrames> inFrames = do_QueryInterface(finder);
    nsCOMPtr<mozIDOMWindowProxy> frame;
    if (inFrames) inFrames->GetCurrentSearchFrame(getter_AddRefs(frame));
    nsCOMPtr<nsIInterfaceRequestor> fr = do_QueryInterface(frame);
    if (fr) {
      nsCOMPtr<nsIWebNavigation> nav;
      fr->GetInterface(NS_GET_IID(nsIWebNavigation), getter_AddRefs(nav));
      dsr = do_QueryInterface(nav);
    }
    if (!dsr) {
      nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
      dsr = do_QueryInterface(ds);
    }
    nsCOMPtr<nsISelectionDisplay> disp;
    if (dsr) dsr->GetInterface(NS_GET_IID(nsISelectionDisplay), getter_AddRefs(disp));
    nsCOMPtr<nsISelectionController> ctl = do_QueryInterface(disp);
    nsCOMPtr<nsISelection> sel;
    if (ctl) ctl->GetSelection(nsISelectionController::SELECTION_NORMAL, getter_AddRefs(sel));
    bool collapsed = true;
    if (sel && NS_SUCCEEDED(sel->GetIsCollapsed(&collapsed)) && !collapsed) {
      if (forward) sel->CollapseToStart(); else sel->CollapseToEnd();
    }
  }
  // A step, and a word grown by a letter, go on from the window of the last match. The docshell hands its finder out
  // set to the focused window
  // (nsDocShell::EnsureFind), and a card's focus could be back on the page by then while the match stood in a frame:
  // the step searched the page from a selection left there, and its count read that one (Mojo, find round
  // 2026-11-19: Next from the frame's match said 5 of 6).
  nsCOMPtr<nsIWebBrowserFindInFrames> stepFrames = do_QueryInterface(finder);
  if (stepFrames && mChrome->mLastFindFrame && mLastFind == text) {
    nsCOMPtr<mozIDOMWindowProxy> last = do_QueryReferent(mChrome->mLastFindFrame);
    if (last) stepFrames->SetCurrentSearchFrame(last);
  }
  NS_ConvertUTF8toUTF16 s(text);
  finder->SetSearchString(s.get());
  finder->SetFindBackwards(!forward);
  finder->SetSearchFrames(true);
  finder->SetWrapFind(true);
  // the page's own window.find() sets these on this same finder (nsGlobalWindow::Find): the browser's search is
  // always any case and any part of a word, as its count is (Codex review 2026-11-19)
  finder->SetMatchCase(false);
  finder->SetEntireWord(false);
  // WHY THIS USED TO CRASH, since the note it replaces was wrong for two weeks. FindNext was
  // recorded as faulting on "a frame-selection controller the offscreen browser doesn't set
  // up". It is not the selection machinery: `nsWebBrowserFind::SearchInFrame` does a
  // same-origin check via `nsContentUtils::SubjectPrincipal()`, and that function starts with
  //     if (!GetCurrentJSContext()) MOZ_CRASH("… without an AutoJSAPI on the stack is forbidden")
  // An EMBEDDER calls FindNext from C++ with no script on the stack, so there is no JSContext
  // and the deliberate abort fires — presenting as SIGSEGV at address 0, which is exactly the
  // fault that was measured. Traced by instrumenting the engine: the crash lands between
  // "before SearchInFrame" and any selection work at all. Patch 0015 makes the check consult
  // the subject principal only when a JSContext exists; with none, the caller is native
  // embedding code, already inside libxul's own process holding this docShell's finder.
  bool found = false;
  // A step from a match inside a text field. The engine's finder goes on from a field's own selection only while the
  // field has the focus, and here it has not (the find bar has the keyboard): the finder started again at the top of
  // the page, and no match after a field was ever reached. The page's component moves on inside the field (1), or
  // puts the document's selection just past it for the finder (2).
  // Another word (a letter more) with the match in a field is asked the same way: it looks on from where the match
  // starts, in the field first (the review 2026-11-21b, F-006).
  if (FindStepInField(text, step ? (forward ? 'f' : 'b') : 'n') == 1) {
    fprintf(stderr, "[jihad-bs] find (%u bytes) -> 1 (the next in its field)\n", (unsigned)strlen(text));
    return true;
  }
  finder->FindNext(&found);
  if (found && stepFrames) {
    // One selection on the page: the match's. The engine's own finder clears only the window that had the focus
    // (nsWebBrowserFind::OnFind), and a selection left in another frame was taken for the current match.
    nsCOMPtr<mozIDOMWindowProxy> at;
    stepFrames->GetCurrentSearchFrame(getter_AddRefs(at));
    mChrome->mLastFindFrame = do_GetWeakReference(at);
    nsCOMPtr<nsIDocShell> rootDs = GetDocShell(mChrome->mBrowser);
    nsCOMPtr<nsISimpleEnumerator> en;
    if (rootDs) rootDs->GetDocShellEnumerator(nsIDocShellTreeItem::typeAll, nsIDocShell::ENUMERATE_FORWARDS,
                                              getter_AddRefs(en));
    bool more = false;
    while (en && NS_SUCCEEDED(en->HasMoreElements(&more)) && more) {
      nsCOMPtr<nsISupports> item;
      if (NS_FAILED(en->GetNext(getter_AddRefs(item)))) break;
      nsCOMPtr<nsIDocShell> ds = do_QueryInterface(item);
      nsCOMPtr<nsIDocShellTreeItem> ti = do_QueryInterface(item);
      nsCOMPtr<mozIDOMWindowProxy> w = ti ? ti->GetWindow() : nullptr;
      if (!ds || !w || w == at) continue;
      nsCOMPtr<nsIInterfaceRequestor> dr = do_QueryInterface(ds);
      nsCOMPtr<nsISelectionDisplay> d;
      if (dr) dr->GetInterface(NS_GET_IID(nsISelectionDisplay), getter_AddRefs(d));
      nsCOMPtr<nsISelectionController> c = do_QueryInterface(d);
      nsCOMPtr<nsISelection> other;
      if (c) c->GetSelection(nsISelectionController::SELECTION_NORMAL, getter_AddRefs(other));
      if (other) other->RemoveAllRanges();
    }
  }
  // never the text: it is what the person typed (F-163); its length tells one search from the next
  fprintf(stderr, "[jihad-bs] find (%u bytes) -> %d\n", (unsigned)strlen(text), (int)found);
  return found;
}

// --- caret-aware editing over the focused <input>/<textarea> --------------------------------
// The engine editor DOES work in the headless/offscreen build (validated on-device: Focus,
// GetValue/SetValue, GetSelectionStart/SetSelectionRange are all crash-free
// after UXP patch 0010). So we keep the ENGINE'S selection as the caret and edit the value
// around it, instead of the old append-only content-attribute mutation. Value get/set + caret
// get/set work for BOTH <input> and <textarea> (identical HTML API, different XPCOM interfaces).
static bool edGetValue(nsIDOMElement* el, nsAString& v) {
  nsCOMPtr<nsIDOMHTMLInputElement> in = do_QueryInterface(el);
  if (in) { in->GetValue(v); return true; }
  nsCOMPtr<nsIDOMHTMLTextAreaElement> ta = do_QueryInterface(el);
  if (ta) { ta->GetValue(v); return true; }
  return false;
}
static bool edSetValue(nsIDOMElement* el, const nsAString& v) {
  nsCOMPtr<nsIDOMHTMLInputElement> in = do_QueryInterface(el);
  if (in) { in->SetValue(v); return true; }
  nsCOMPtr<nsIDOMHTMLTextAreaElement> ta = do_QueryInterface(el);
  if (ta) { ta->SetValue(v); return true; }
  return false;
}
static bool edSetCaret(nsIDOMElement* el, int32_t pos) {
  nsCOMPtr<nsIDOMHTMLInputElement> in = do_QueryInterface(el);
  if (in) return NS_SUCCEEDED(in->SetSelectionRange(pos, pos, NS_LITERAL_STRING("")));
  nsCOMPtr<nsIDOMHTMLTextAreaElement> ta = do_QueryInterface(el);
  if (ta) return NS_SUCCEEDED(ta->SetSelectionRange(pos, pos, NS_LITERAL_STRING("")));
  return false;
}
// True for a TEXT-entry control: a <textarea>, or an <input> of a text-like type. Used to reject
// retargeting the edit target to a checkbox/radio/submit/button <input> (all nsIDOMHTMLInputElement)
// when a focus handler moved focus there (Codex F-270).
static bool edIsTextInput(nsIDOMElement* el) {
  if (!el) return false;
  nsCOMPtr<nsIDOMHTMLTextAreaElement> ta = do_QueryInterface(el);
  if (ta) return true;
  nsCOMPtr<nsIDOMHTMLInputElement> in = do_QueryInterface(el);
  if (!in) return false;
  nsAutoString ty; el->GetAttribute(NS_LITERAL_STRING("type"), ty);
  std::string t = NS_ConvertUTF16toUTF8(ty).get();
  for (char& c : t) c = (char)tolower((unsigned char)c);
  return t.empty() || t == "text" || t == "search" || t == "email" || t == "url" ||
         t == "tel" || t == "number" || t == "password";
}

// True for anything the VKB should serve: a text control or a contentEditable region.
static bool edIsEditable(nsIDOMElement* el) {
  if (edIsTextInput(el)) return true;
  nsCOMPtr<nsIDOMHTMLElement> h = do_QueryInterface(el);
  if (!h) return false;
  bool ce = false; h->GetIsContentEditable(&ce);
  return ce;
}

// The control a focused element BELONGS to. An <input type=number> is drawn by an anonymous text
// field inside it, and that inner field — not the control — is what the engine focuses and what
// the focus manager reports. Editing the inner field changes what is on screen and nothing else:
// the control's own value never moves, so a form submits the old number and `change` never reaches
// the page (the control swallows the inner field's own events by design). Measured on the device
// 2026-10-01: a number typed into an about:preferences field logged
// `insert: branch=value/sel tag=[INPUT] type=[text] ... inDoc=0` — an anonymous text field, where
// the row is type=number — showed in the field, and was never saved. Every place that adopts "what
// is focused" as the edit target goes through here, so the target is always the page's own control.
// Trivial getters only: safe from the focus listener.
static already_AddRefed<nsIDOMElement> edHostControl(nsIDOMElement* el) {
  nsCOMPtr<nsIDOMElement> out = el;
  nsCOMPtr<nsIDOMNode> n = do_QueryInterface(el);
  nsCOMPtr<nsIDOMDocument> doc; if (n) n->GetOwnerDocument(getter_AddRefs(doc));
  nsCOMPtr<nsIDOMDocumentXBL> xbl = do_QueryInterface(doc);
  if (xbl) {
    nsCOMPtr<nsIDOMElement> host; xbl->GetBindingParent(n, getter_AddRefs(host));
    nsCOMPtr<nsIDOMHTMLInputElement> in = do_QueryInterface(host);
    if (in) out = host;
  }
  return out.forget();
}

// Engine focus/blur observer (Atlas IM-context port). Runs SYNCHRONOUSLY inside engine event
// dispatch (during PumpFor), so it must only flip flags/swap COMPtrs — no engine calls, no
// navigation (the F-219 crash class). The VKB emission happens later, from PollEngineFocus in
// the guarded pump. Registered capture-phase on the TOP document only (RegisterEngineFocusListener);
// iframe fields don't propagate here — the tap heuristic still covers those.
NS_IMETHODIMP PageChrome::HandleEvent(nsIDOMEvent* aEvent) {
  if (!aEvent) return NS_OK;
  nsAutoString type; aEvent->GetType(type);
  nsCOMPtr<nsIDOMEventTarget> t; aEvent->GetTarget(getter_AddRefs(t));
  nsCOMPtr<nsIDOMElement> raw = do_QueryInterface(t);
  if (type.EqualsLiteral("InstallBrowserTheme") || type.EqualsLiteral("PreviewBrowserTheme") ||
      type.EqualsLiteral("ResetBrowserThemePreview")) {
    if (type.EqualsLiteral("ResetBrowserThemePreview")) { mThemeKind = "reset"; mThemeJson.clear(); return NS_OK; }
    if (!raw) return NS_OK;                              // the theme rides on an element
    nsAutoString json; raw->GetAttribute(NS_LITERAL_STRING("data-browsertheme"), json);
    if (json.IsEmpty() || json.Length() > 16384) return NS_OK;   // no theme, or not a theme
    // Who asked, taken NOW from the element's own document — not from whatever the page is
    // by the time the pump runs (Codex 2026-10-06: dispatch then navigate would have put
    // another site's name on the confirm, and relative image URLs would resolve against it).
    nsCOMPtr<nsIDOMNode> rn = do_QueryInterface(raw);
    nsCOMPtr<nsIDOMDocument> od; if (rn) rn->GetOwnerDocument(getter_AddRefs(od));
    nsAutoString du, bu;
    if (od) od->GetDocumentURI(du);
    if (rn) rn->GetDOMBaseURI(bu);
    if (du.IsEmpty()) return NS_OK;
    mThemeKind = type.EqualsLiteral("InstallBrowserTheme") ? "install" : "preview";
    mThemeJson = NS_ConvertUTF16toUTF8(json).get();
    mThemeOrigin = NS_ConvertUTF16toUTF8(du).get();
    mThemeBase = NS_ConvertUTF16toUTF8(bu.IsEmpty() ? du : bu).get();
    return NS_OK;
  }
  if (!raw) return NS_OK;   // window/document focus transitions — not a field
  // A listener on the document sees an event from anonymous content retargeted to its host: a XUL
  // <textbox> (about:addons' search field) arrives as the <textbox>, which no test calls editable,
  // so a real focus on its inner field read as a focus elsewhere and lowered the keyboard the tap
  // had just raised (by finger 2026-11-05: the hide key, a tap on the field, the keyboard up and
  // down at once). The original target is the field itself; edHostControl still folds an inner
  // field of an <input> back to the input.
  nsCOMPtr<nsIDOMEventTarget> ot; aEvent->GetOriginalTarget(getter_AddRefs(ot));
  nsCOMPtr<nsIDOMElement> orig = do_QueryInterface(ot);
  nsCOMPtr<nsIDOMElement> el = edHostControl(orig ? orig.get() : raw.get());
  if (type.EqualsLiteral("focus")) {
    bool text = edIsEditable(el);
    mEngineFocusIsText = text;
    mEngineFocusEvent = true;
    // Track the ENGINE's focused field as the type target so keystrokes follow script-driven
    // focus moves (login flows that swap fields), not just taps — but only once the user has
    // interacted with the page. Gating the RETARGET on the same mUserInteracted flag as the VKB
    // raise keeps key routing consistent with it (inspector P3): a load-time autofocus neither
    // raises the keyboard NOR captures the raw-key path (KeyEvent falls through to SendKeyEvent
    // exactly as before this feature — matters for desktop/synthetic-key callers).
    mFocusedEditable = (text && mUserInteracted) ? el : nullptr;
  } else if (type.EqualsLiteral("blur")) {
    // Only a blur OF the tracked field lowers the VKB — a blur elsewhere (a button losing
    // focus as the user taps the field) must not clobber the just-set focus state.
    if (mFocusedEditable && el == mFocusedEditable) {
      mEngineFocusIsText = false;
      mEngineFocusEvent = true;
      mFocusedEditable = nullptr;
    }
  }
  return NS_OK;
}

// Read the selection [start,end], normalized (start<=end) and clamped to the value length. Returns
// false when the element exposes no text-selection API — notably <input type=number>/email/etc.,
// whose selectionStart is null (Codex F-220); callers then fall back to an append-at-end edit.
static bool edGetSelection(nsIDOMElement* el, const nsAString& v, int32_t* s, int32_t* e) {
  int32_t a = 0, b = 0; bool ok = false;
  nsCOMPtr<nsIDOMHTMLInputElement> in = do_QueryInterface(el);
  if (in) ok = NS_SUCCEEDED(in->GetSelectionStart(&a)) && NS_SUCCEEDED(in->GetSelectionEnd(&b));
  else { nsCOMPtr<nsIDOMHTMLTextAreaElement> ta = do_QueryInterface(el);
         if (ta) ok = NS_SUCCEEDED(ta->GetSelectionStart(&a)) && NS_SUCCEEDED(ta->GetSelectionEnd(&b)); }
  if (!ok) return false;
  int32_t len = (int32_t)v.Length();
  if (a < 0) a = 0; if (a > len) a = len;
  if (b < 0) b = 0; if (b > len) b = len;
  if (a > b) { int32_t t = a; a = b; b = t; }
  *s = a; *e = b; return true;
}
// True when UTF-16 index i is the LOW half of a surrogate pair whose HIGH half is at i-1, so a
// caret step / delete spanning it must move by two units to stay on a code-point boundary.
static bool edIsPairBoundaryLow(const nsAString& v, int32_t i) {
  if (i <= 0 || i >= (int32_t)v.Length()) return false;
  char16_t lo = v.CharAt(i), hi = v.CharAt(i - 1);
  return lo >= 0xDC00 && lo <= 0xDFFF && hi >= 0xD800 && hi <= 0xDBFF;
}

// Dispatch a bubbling DOM 'input' event on the focused editable if a value edit is pending (see the
// header). Called only from the guarded pump loop (BrowserPageGoanna::pump), never from keyDown.
void GoannaRenderPage::FlushPendingInputEvent() {
  if (!mChrome || !mChrome->mPendingInputEl) return;
  nsCOMPtr<nsIDOMElement> el = mChrome->mPendingInputEl;   // the element that was EDITED (F-266)...
  mChrome->mPendingInputEl = nullptr;                      // ...not necessarily the current focus
  nsCOMPtr<nsIDOMNode> node = do_QueryInterface(el);
  if (!node) return;
  nsCOMPtr<nsIDOMDocument> doc; node->GetOwnerDocument(getter_AddRefs(doc));
  if (!doc) return;
  nsCOMPtr<nsIDOMEvent> ev;
  doc->CreateEvent(NS_LITERAL_STRING("Event"), getter_AddRefs(ev));
  if (!ev) return;
  ev->InitEvent(NS_LITERAL_STRING("input"), true, false);   // bubbles, non-cancelable
  nsCOMPtr<nsIDOMEventTarget> tgt = do_QueryInterface(el);
  bool dummy = false; if (tgt) tgt->DispatchEvent(ev, &dummy);
  // A person's key changed this field: the one thing that raises the form history's offered values (T-679). Said
  // here and not heard from the page's `input` events, which a page and the browser's own login fill also make.
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  if (obs && mChrome) obs->NotifyObservers(el, "jihad-formfill-typed", nullptr);
}

// Dispatch the `change` the engine will not: see PageChrome::mEditedEl. Due once the edited field
// is no longer its document's active element (the user tapped elsewhere, Tab moved on, script
// moved focus), or at once when `force` is set (Enter, just before an implicit form submission —
// the order a page's own validation expects). Nothing is dispatched when the value is back to what
// it was before the first edit, which is what a browser does. Like `input`, this runs page script,
// so it is called only from the guarded pump loop, never from a key callback.
// Measured before this existed (2026-10-01, about:preferences on the device): a number typed into
// a settings field showed in the field and was never saved, because that page — like most forms —
// saves on `change`.
void GoannaRenderPage::FlushPendingChangeEvent(bool force) {
  if (!mChrome || !mChrome->mEditedEl) return;
  nsCOMPtr<nsIDOMElement> el = mChrome->mEditedEl;
  nsCOMPtr<nsIDOMNode> node = do_QueryInterface(el);
  nsCOMPtr<nsIDOMDocument> doc; if (node) node->GetOwnerDocument(getter_AddRefs(doc));
  // A field in a document that has since been navigated away from gets no event: nobody is
  // listening, and holding its element would keep the old document alive.
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  nsCOMPtr<nsIContentViewer> cv; if (ds) ds->GetContentViewer(getter_AddRefs(cv));
  nsCOMPtr<nsIDOMDocument> cur; if (cv) cv->GetDOMDocument(getter_AddRefs(cur));
  if (!doc || doc != cur) { mChrome->mEditedEl = nullptr; mChrome->mEditedBaseline.Truncate(); return; }
  if (!force) {
    nsCOMPtr<nsIDOMElement> act; doc->GetActiveElement(getter_AddRefs(act));
    act = edHostControl(act);
    if (act == el) return;   // still being edited
  }
  nsAutoString now;
  bool changed = edGetValue(el, now) && !now.Equals(mChrome->mEditedBaseline);
  mChrome->mEditedEl = nullptr; mChrome->mEditedBaseline.Truncate();
  if (!changed) return;
  nsCOMPtr<nsIDOMEvent> ev;
  doc->CreateEvent(NS_LITERAL_STRING("Event"), getter_AddRefs(ev));
  if (!ev) return;
  ev->InitEvent(NS_LITERAL_STRING("change"), true, false);   // bubbles, non-cancelable
  nsCOMPtr<nsIDOMEventTarget> tgt = do_QueryInterface(el);
  bool dummy = false; if (tgt) tgt->DispatchEvent(ev, &dummy);
}

// T-131 (cavekit-preferences-ui.md R6) DIAGNOSIS INSTRUMENT — deliberately NOT a fix.
// The recorded fact this exists to explain: typing lands on an ordinary file:// page and does NOT on
// about:preferences, where the tap IS classified correctly (the daemon logged `editorFocused=1
// fieldType=0`) yet the field's rendered value never changes. From outside the daemon at least four
// different paths produce that one symptom and nothing distinguishes them, so print WHICH ran:
//   branch=NO-TARGET      mFocusedEditable was null when the text arrived — nothing was edited
//   branch=value/sel      the normal caret-aware edit
//   branch=value/append   no selection API on this control (edGetSelection false, F-220)
//   branch=textContent    edGetValue says this is not an <input>/<textarea> at all
// plus, on the branches that DO edit, whether the edit STUCK (`readback`, a length read straight
// back off the element) and whether the element is still IN THE DOCUMENT (`inDoc`).
// `inDoc` is here because the criterion's two named candidates do not cover the case this page can
// produce on its own: preferences.js REBUILDS its rows (the pane switcher rebuilds the DOM — the same
// rebuild that made R6's scroll defect need a re-measure), and a DETACHED <input> takes and returns a
// value perfectly while being invisible on screen. readback==want with inDoc=0 is precisely the
// recorded symptom, and no probe short of this could tell it apart from a refused setter.
// NEVER logs the text or the value — this path also carries <input type=password> (F-163). Branch,
// tag/type and LENGTHS only, and only when JIHAD_LOG_INSERT is set, so a normal session is untouched.
static void jihadLogInsertBranch(nsIDOMElement* el, const char* branch, int before, int want) {
  nsAutoString tag, ty;
  if (el) { el->GetTagName(tag); el->GetAttribute(NS_LITERAL_STRING("type"), ty); }
  nsAutoString rb;
  int readback = (el && edGetValue(el, rb)) ? (int)rb.Length() : -1;
  int inDoc = -1;
  nsCOMPtr<nsIDOMNode> n = do_QueryInterface(el);
  if (n) {
    nsCOMPtr<nsIDOMDocument> d; n->GetOwnerDocument(getter_AddRefs(d));
    nsCOMPtr<nsIDOMNode> dn = do_QueryInterface(d);
    bool has = false;
    if (dn && NS_SUCCEEDED(dn->Contains(n, &has))) inDoc = has ? 1 : 0;
  }
  fprintf(stderr,
          "[jihad-bs] insert: branch=%s tag=[%s] type=[%s] before=%d want=%d readback=%d inDoc=%d\n",
          branch, el ? NS_ConvertUTF16toUTF8(tag).get() : "null",
          el ? NS_ConvertUTF16toUTF8(ty).get() : "", before, want, readback, inDoc);
}

static bool jihadPasteHeldImage(nsIWebBrowser* wb, const char* text);   // T-688, defined with CopyImageAt

void GoannaRenderPage::InsertText(const char* text) {
  static const bool kLogInsert = getenv("JIHAD_LOG_INSERT") != nullptr;   // T-131 instrument
  // T-688: the card's Paste of the address Copy Image left on the system's clipboard, into a rich editor, is the picture
  if (mChrome && jihadPasteHeldImage(mChrome->mBrowser, text)) return;
  // T-131: recover a focused editable the engine's focus-event tracking missed. In a CHROME
  // document (about:preferences) the capture-phase focus listener registered on the top CONTENT
  // document (PageChrome::HandleEvent) never sees the field's focus event, so mFocusedEditable
  // stays null even though the document HAS a focused editable — device-diagnosed 2026-08-15 as
  // `insert: branch=NO-TARGET editable=0` on a prefs field. document.activeElement is per-document
  // and NOT subject to the focus-manager's window-scoping the diagnosis flagged, so it recovers the
  // target here. Only fires when tracking already failed, so content pages (where mFocusedEditable
  // is set correctly) are untouched, and a genuinely-unfocused page yields a non-text activeElement
  // (body/null) that edIsTextInput rejects — no false target.
  if (mChrome && !mChrome->mFocusedEditable && text && *text) {
    nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
    nsCOMPtr<nsIContentViewer> cv; if (ds) ds->GetContentViewer(getter_AddRefs(cv));
    nsCOMPtr<nsIDOMDocument> doc; if (cv) cv->GetDOMDocument(getter_AddRefs(doc));
    nsCOMPtr<nsIDOMElement> act; if (doc) doc->GetActiveElement(getter_AddRefs(act));
    act = edHostControl(act);
    if (act && edIsTextInput(act)) {
      mChrome->mFocusedEditable = act;
      if (kLogInsert)
        fprintf(stderr, "[jihad-bs] insert: recovered editable from document.activeElement\n");
    }
  }
  if (!mChrome || !mChrome->mFocusedEditable || !text || !*text) {
    // The whole point of the run: "no focused editable" must be VISIBLE, not inferred from silence.
    if (kLogInsert)
      fprintf(stderr, "[jihad-bs] insert: branch=NO-TARGET chrome=%d editable=%d text=%s\n",
              mChrome ? 1 : 0, (mChrome && mChrome->mFocusedEditable) ? 1 : 0,
              text ? (*text ? "ok" : "empty") : "null");
    return;
  }
  mChrome->mPendingInputEl = mChrome->mFocusedEditable;   // fire 'input' from pump (F-238) on THIS field
  nsCOMPtr<nsIDOMElement> el = mChrome->mFocusedEditable;
  NS_ConvertUTF8toUTF16 t(text);
  nsAutoString v;
  if (edGetValue(el, v)) {
    int32_t s, e;
    if (edGetSelection(el, v, &s, &e)) {
      // Replace the selected range [s,e] (a collapsed caret has s==e) with the text, then put the
      // caret just past it. Replacing the selection is what makes onfocus=this.select() fields (e.g.
      // a search box) type correctly instead of appending to the selected text (Codex F-221).
      nsAutoString nv; nv.Append(Substring(v, 0, s)); nv.Append(t); nv.Append(Substring(v, e));
      mChrome->NoteValueEdit(el, v);
      edSetValue(el, nv);
      int32_t nc = s + (int32_t)t.Length();
      edSetCaret(el, nc);
      if (nc >= (int32_t)nv.Length()) el->SetScrollLeft(1 << 24);   // caret at end -> keep visible
      if (kLogInsert) jihadLogInsertBranch(el, "value/sel", (int)v.Length(), (int)nv.Length());
    } else {
      // A value control with no selection API (<input type=number> etc., Codex F-220): append at
      // the end via the live value setter (SetTextContent would not update the control's value).
      // KNOWN LIMITATION (Codex F-242): <input type=number> sanitizes .value, so a temporarily-
      // invalid prefix (a lone leading "-", or "1." mid-decimal) is dropped — typing "-1" yields
      // "1". Faithfully supporting that needs the engine's own text-control editor buffer, which we
      // bypass; acceptable for now since numeric entry is normally left-to-right and valid.
      nsAutoString nv(v); nv.Append(t);
      mChrome->NoteValueEdit(el, v);
      edSetValue(el, nv); el->SetScrollLeft(1 << 24);
      if (kLogInsert) jihadLogInsertBranch(el, "value/append", (int)v.Length(), (int)nv.Length());
    }
    return;
  }
  // contentEditable / other: append via textContent (no value-based caret model here).
  nsCOMPtr<nsIDOMNode> node = do_QueryInterface(el);
  if (node) { nsAutoString cv; node->GetTextContent(cv); cv.Append(t); node->SetTextContent(cv); }
  // before/want are -1 here on purpose: this branch has no value model, so a LENGTH would be a lie.
  if (kLogInsert) jihadLogInsertBranch(el, node ? "textContent" : "no-node", -1, -1);
}

// Drop the last USER-PERCEIVED character: one UTF-16 code unit, or two if it is a surrogate pair
// (e.g. an emoji), so Backspace never leaves a malformed lone surrogate (Jihad review F-187).
static void jihadTrimLastChar(nsAutoString& v) {
  uint32_t len = v.Length();
  if (len == 0) return;
  uint32_t drop = 1;
  if (len >= 2) {
    char16_t lo = v.CharAt(len - 1), hi = v.CharAt(len - 2);
    if (lo >= 0xDC00 && lo <= 0xDFFF && hi >= 0xD800 && hi <= 0xDBFF) drop = 2;  // low+high surrogate
  }
  v.Truncate(len - drop);
}

// Backspace: delete the code point immediately BEFORE the engine caret (surrogate-aware), then
// keep the caret where the deleted text was. The VKB delivers Backspace as a keyDown.
void GoannaRenderPage::DeleteBackward() {
  if (!mChrome || !mChrome->mFocusedEditable) return;
  // NB: mark the pending 'input' event only when a value change ACTUALLY happens (F-267) — a
  // Backspace at position 0 / on an empty field mutates nothing and must not fire input.
  nsCOMPtr<nsIDOMElement> el = mChrome->mFocusedEditable;
  nsAutoString v;
  if (edGetValue(el, v)) {
    int32_t s, e;
    if (edGetSelection(el, v, &s, &e)) {
      if (s != e) {   // a range is selected: Backspace deletes the whole selection (Codex F-221)
        nsAutoString nv; nv.Append(Substring(v, 0, s)); nv.Append(Substring(v, e));
        mChrome->NoteValueEdit(el, v);
        edSetValue(el, nv); edSetCaret(el, s); mChrome->mPendingInputEl = el; return;
      }
      if (s == 0) return;   // nothing before the caret: no mutation, no input event
      int32_t drop = edIsPairBoundaryLow(v, s - 1) ? 2 : 1; if (drop > s) drop = s;
      nsAutoString nv; nv.Append(Substring(v, 0, s - drop)); nv.Append(Substring(v, s));
      mChrome->NoteValueEdit(el, v);
      edSetValue(el, nv); edSetCaret(el, s - drop); mChrome->mPendingInputEl = el; return;
    }
    if (!v.IsEmpty()) {
      mChrome->NoteValueEdit(el, v);
      jihadTrimLastChar(v); edSetValue(el, v); mChrome->mPendingInputEl = el;
    }
    return;
  }
  nsCOMPtr<nsIDOMNode> node = do_QueryInterface(el);   // contentEditable
  if (node) {
    nsAutoString cv; node->GetTextContent(cv);
    if (!cv.IsEmpty()) { jihadTrimLastChar(cv); node->SetTextContent(cv); mChrome->mPendingInputEl = el; }
  }
}

static bool edIsSpace(char16_t c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }

// Accelerated Backspace: delete a whole word before the caret (the run of whitespace immediately
// before the caret, then the run of non-whitespace) — used when Backspace is held long enough to
// auto-repeat, so clearing a long field is quick. If a range is selected it deletes that instead.
void GoannaRenderPage::DeleteBackwardWord() {
  if (!mChrome || !mChrome->mFocusedEditable) return;
  nsCOMPtr<nsIDOMElement> el = mChrome->mFocusedEditable;
  nsAutoString v; int32_t s, e;
  if (edGetValue(el, v) && edGetSelection(el, v, &s, &e)) {
    if (s != e) {   // selection present: delete it
      nsAutoString nv; nv.Append(Substring(v, 0, s)); nv.Append(Substring(v, e));
      mChrome->NoteValueEdit(el, v);
      edSetValue(el, nv); edSetCaret(el, s); mChrome->mPendingInputEl = el; return;
    }
    if (s == 0) return;   // nothing before the caret: no mutation (F-267)
    int32_t i = s;
    while (i > 0 && edIsSpace(v.CharAt(i - 1))) i--;          // trailing whitespace
    while (i > 0 && !edIsSpace(v.CharAt(i - 1))) i--;         // the word itself
    if (i >= s) i = s - 1;                                    // guarantee progress
    if (edIsPairBoundaryLow(v, i)) i--;                       // never split a surrogate pair (F-187)
    nsAutoString nv; nv.Append(Substring(v, 0, i)); nv.Append(Substring(v, s));
    mChrome->NoteValueEdit(el, v);
    edSetValue(el, nv); edSetCaret(el, i); mChrome->mPendingInputEl = el;
    return;
  }
  DeleteBackward();   // number/contentEditable: no word model — remove one char
}

// Non-character editing keys, applied at the engine selection of the focused <input>/<textarea>.
// Arrows/Home/End move/collapse the caret; Delete removes the selection or the code point after the
// caret; Tab moves focus to the next/prev field. (Enter is handled by HandleEnter, deferred to the
// pump loop, because it may submit a form and navigate — Codex F-219/F-223.)
void GoannaRenderPage::EditKey(int action) {
  if (!mChrome || !mChrome->mFocusedEditable) return;
  nsCOMPtr<nsIDOMElement> el = mChrome->mFocusedEditable;
  nsAutoString v; int32_t s, e;
  if (!edGetValue(el, v) || !edGetSelection(el, v, &s, &e)) return;   // no caret model (number/CE)
  int32_t len = (int32_t)v.Length();
  const bool hasSel = (s != e);
  const int32_t c = e;   // caret reference = the focus (right) end of the selection
  switch (action) {
    case EK_LEFT:  if (hasSel) edSetCaret(el, s);
                   else if (c > 0)   edSetCaret(el, c - (edIsPairBoundaryLow(v, c - 1) ? 2 : 1)); break;
    case EK_RIGHT: if (hasSel) edSetCaret(el, e);
                   else if (c < len) edSetCaret(el, c + (edIsPairBoundaryLow(v, c + 1) ? 2 : 1)); break;
    // Home/End: the start/end of the caret's LINE (the whole value for a single-line field).
    case EK_HOME: { int32_t ls = c; while (ls > 0 && v.CharAt(ls - 1) != '\n') ls--; edSetCaret(el, ls); break; }
    case EK_END:  { int32_t le = c; while (le < len && v.CharAt(le) != '\n') le++; edSetCaret(el, le); break; }
    case EK_UP: case EK_DOWN: {
      // Move to the same column on the adjacent line. For a single-line <input> (no '\n') this
      // degrades to Home (up) / End (down), which is the expected behaviour.
      int32_t lineStart = c; while (lineStart > 0 && v.CharAt(lineStart - 1) != '\n') lineStart--;
      int32_t col = c - lineStart, target;
      if (action == EK_UP) {
        if (lineStart == 0) { edSetCaret(el, 0); break; }
        int32_t prevEnd = lineStart - 1, prevStart = prevEnd;
        while (prevStart > 0 && v.CharAt(prevStart - 1) != '\n') prevStart--;
        int32_t prevLen = prevEnd - prevStart;
        target = prevStart + (col < prevLen ? col : prevLen);
      } else {
        int32_t nextStart = c; while (nextStart < len && v.CharAt(nextStart) != '\n') nextStart++;
        if (nextStart >= len) { edSetCaret(el, len); break; }
        nextStart++;   // skip the '\n'
        int32_t nextEnd = nextStart; while (nextEnd < len && v.CharAt(nextEnd) != '\n') nextEnd++;
        int32_t nextLen = nextEnd - nextStart;
        target = nextStart + (col < nextLen ? col : nextLen);
      }
      if (edIsPairBoundaryLow(v, target)) target--;   // never land between a surrogate pair (F-224)
      edSetCaret(el, target);
      break;
    }
    case EK_DELETE: {
      if (hasSel) {   // forward-Delete with a selection removes the selection
        nsAutoString nv; nv.Append(Substring(v, 0, s)); nv.Append(Substring(v, e));
        mChrome->NoteValueEdit(el, v);
        edSetValue(el, nv); edSetCaret(el, s); mChrome->mPendingInputEl = el; break;
      }
      if (c >= len) break;   // nothing after the caret: no mutation, no input event (F-267)
      int32_t drop = edIsPairBoundaryLow(v, c + 1) ? 2 : 1; if (c + drop > len) drop = len - c;
      nsAutoString nv; nv.Append(Substring(v, 0, c)); nv.Append(Substring(v, c + drop));
      mChrome->NoteValueEdit(el, v);
      edSetValue(el, nv); edSetCaret(el, c); mChrome->mPendingInputEl = el;
      break;
    }
    default: break;
  }
}

// Enter in the focused editable. A <textarea> inserts a newline; a single-line <input> performs
// implicit form submission — click the form's submit control (so onclick/onsubmit + validation run)
// or, if none, submit the form directly. This NAVIGATES, so it must only run from the guarded pump()
// loop (BrowserPageGoanna defers Enter there), never synchronously from the YAP key callback (F-219).
// Whether a 'submit' reached a form while a key was dispatched (the engine's own implicit submission of an Enter
// keypress in a one-line field, HTMLInputElement::MaybeSubmitForm), and whether the page's onsubmit cancelled it.
class SubmitSeen final : public nsIDOMEventListener {
public:
  NS_DECL_ISUPPORTS
  NS_IMETHOD HandleEvent(nsIDOMEvent* aEvent) override { mSaw = true; mEvent = aEvent; return NS_OK; }
  bool Saw() const { return mSaw; }
  bool Cancelled() const { bool p = false; if (mEvent) mEvent->GetDefaultPrevented(&p); return p; }
private:
  ~SubmitSeen() {}
  bool mSaw = false;
  nsCOMPtr<nsIDOMEvent> mEvent;
};
NS_IMPL_ISUPPORTS(SubmitSeen, nsIDOMEventListener)

bool GoannaRenderPage::HandleEnter() {
  if (!mChrome || !mChrome->mFocusedEditable) return false;
  NotifyChrome("jihad-formfill-close", "enter");   // Enter is not a choice from the offered form values: the list goes
  nsCOMPtr<nsIDOMElement> el = mChrome->mFocusedEditable;
  nsCOMPtr<nsIDOMHTMLTextAreaElement> ta = do_QueryInterface(el);
  if (ta) {
    // A newline, not a submit — but the PAGE sees the key first. A site whose search box is a
    // <textarea> submits on an Enter keydown of its own (duckduckgo.com, by finger 2026-10-25:
    // the query typed, Enter did nothing, the magnifier searched): a real keydown + keypress go
    // in, and a page that cancels either has handled the key. Otherwise the editor's own
    // default action on the keypress is the line break; if nothing changed (the keypress path
    // carries no character, see KeyEvent), the newline is inserted as before.
    nsAutoString before; ta->GetValue(before);
    int32_t selBefore = 0; ta->GetSelectionStart(&selBefore);
    const bool down = KeyEvent("keydown", 13, 0, 0, true);
    const bool press = down && KeyEvent("keypress", 13, 0, 0, true);
    KeyEvent("keyup", 13, 0, 0, true);
    if (!down || !press) {
      fprintf(stderr, "[jihad-bs] enter: the page took the key in its <textarea> (keydown %d keypress %d)\n",
              (int)down, (int)press);
      return false;
    }
    if (!mChrome || !mChrome->mFocusedEditable) return true;   // the handler moved focus / navigated
    nsAutoString after; ta->GetValue(after);
    int32_t selAfter = 0; ta->GetSelectionStart(&selAfter);
    if (after.Equals(before) && selAfter == selBefore) InsertText("\n");
    return false;
  }
  nsCOMPtr<nsIDOMHTMLInputElement> in = do_QueryInterface(el);
  if (!in) return false;
  // The page sees the key first here too (T-686, 2026-11-28: a sign-in page whose script sends on an Enter keydown in
  // its password field, with no form, saw no key at all; nor did a search box or a chat line that does the same). A
  // page that cancels the keydown or the keypress has taken the key: no change, no submission, as in a browser.
  const bool down = KeyEvent("keydown", 13, 0, 0, true);
  if (!down) {
    KeyEvent("keyup", 13, 0, 0, true);
    fprintf(stderr, "[jihad-bs] enter: the page took the key in its field (keydown)\n");
    return false;
  }
  if (!mChrome || !mChrome->mFocusedEditable) return true;   // the handler moved focus / navigated
  // Enter commits the field: `change` first, whether or not there is a form to submit (a search
  // box or a settings field with no form saves on exactly this).
  FlushPendingChangeEvent(true);
  if (!mChrome || !mChrome->mFocusedEditable) return true;   // the handler moved focus / navigated
  nsCOMPtr<nsIDOMHTMLFormElement> form; in->GetForm(getter_AddRefs(form));
  // The keypress: the engine's own default of it is the implicit submission (its form's default button clicked, or
  // the form submitted). A 'submit' seen while it ran is that submission, done or cancelled by the page; none seen
  // (no form, or the engine's default did not run in this embedding) leaves it to FireFormSubmit below, as before.
  // The engine's implicit submission clicks the form's default button first (its onclick runs, and may cancel): a
  // click seen with no submit after it is either that cancel (nothing more is done) or a default the offscreen
  // embedding does not run (FireFormSubmit's comment), which FireFormSubmit then does.
  RefPtr<SubmitSeen> seen = new SubmitSeen(), clicked = new SubmitSeen();
  nsCOMPtr<nsIDOMEventTarget> ftgt = do_QueryInterface(form);
  if (ftgt) {
    ftgt->AddEventListener(NS_LITERAL_STRING("submit"), seen, true);
    ftgt->AddEventListener(NS_LITERAL_STRING("click"), clicked, true);
  }
  const bool press = KeyEvent("keypress", 13, 0, 0, true);
  if (ftgt) {
    ftgt->RemoveEventListener(NS_LITERAL_STRING("submit"), seen, true);
    ftgt->RemoveEventListener(NS_LITERAL_STRING("click"), clicked, true);
  }
  KeyEvent("keyup", 13, 0, 0, true);
  if (!press) {
    fprintf(stderr, "[jihad-bs] enter: the page took the key in its field (keypress)\n");
    return false;
  }
  if (seen->Saw()) {
    fprintf(stderr, "[jihad-bs] enter: the engine submitted the form (%s)\n", seen->Cancelled() ? "cancelled by the page" : "sent");
    if (!seen->Cancelled() && mChrome) mChrome->mFocusedEditable = nullptr;
    return true;
  }
  if (clicked->Saw() && clicked->Cancelled()) {
    fprintf(stderr, "[jihad-bs] enter: the form's default button clicked, its click cancelled by the page\n");
    return true;
  }
  if (!mChrome || !mChrome->mFocusedEditable) return true;   // the handler moved focus / navigated
  if (!form) return false;
  if (clicked->Saw()) fprintf(stderr, "[jihad-bs] enter: the form's default button clicked, no submit followed: submitted here\n");
  // Implicit form submission: validate (honoring novalidate), fire the cancelable 'submit' event so
  // onsubmit runs + can preventDefault, then submit — all crash-safe (FireFormSubmit). Clear the edit
  // target only if a submission was actually ISSUED (a nav is starting): a genuine submit must not be
  // re-run by a second queued Enter (F-264), while a blocked/invalid/cancelled submit keeps focus +
  // the VKB so the user can correct it (F-290). Returns true regardless — a submit was ATTEMPTED, so
  // the pump's Enter drain stops here.
  if (FireFormSubmit(form)) mChrome->mFocusedEditable = nullptr;
  return true;
}

// Tab in the focused editable. A <textarea> inserts a literal tab; a single-line <input> moves
// focus to the next/prev text field (the standard browser behaviour — inserting a tab into a
// search/login value is wrong). Runs from the guarded pump() loop because FocusNextField's Focus()
// fires page focus/blur JS that can navigate (F-219).
void GoannaRenderPage::HandleTab(bool backward) {
  if (!mChrome || !mChrome->mFocusedEditable) return;
  nsCOMPtr<nsIDOMHTMLTextAreaElement> ta = do_QueryInterface(mChrome->mFocusedEditable);
  if (ta && !backward) { InsertText("\t"); return; }   // Shift+Tab leaves a textarea for the field before, as in any browser
  FocusNextField(backward);
}

// Move focus to the next (or previous) text field and make it the type target. Enumerate the
// document's <input>/<textarea> in document order, skipping disabled/readonly (F-222).
void GoannaRenderPage::FocusNextField(bool backward) {
  if (!mChrome || !mChrome->mFocusedEditable) return;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return;
  nsCOMPtr<nsIContentViewer> cv; ds->GetContentViewer(getter_AddRefs(cv));
  if (!cv) return;
  nsCOMPtr<nsIDOMDocument> doc; cv->GetDOMDocument(getter_AddRefs(doc));
  if (!doc) return;
  nsCOMPtr<nsIDOMNodeList> list;
  doc->QuerySelectorAll(NS_LITERAL_STRING(
      "input[type=text],input[type=search],input[type=email],input[type=url],input[type=tel],"
      "input[type=number],input[type=password],input:not([type]),textarea"),
      getter_AddRefs(list));
  uint32_t n = 0; if (list) list->GetLength(&n);
  if (!n) return;
  int32_t cur = -1;
  for (uint32_t i = 0; i < n; ++i) {
    nsCOMPtr<nsIDOMNode> node; list->Item(i, getter_AddRefs(node));
    nsCOMPtr<nsIDOMElement> e = do_QueryInterface(node);
    if (e == mChrome->mFocusedEditable) { cur = (int32_t)i; break; }
  }
  // Step to the next candidate, skipping disabled/readonly fields (F-222). If none of the other
  // fields are focusable, stay put rather than making a readonly field the type target.
  int32_t next = cur; bool found = false;
  for (uint32_t step = 0; step < n; ++step) {
    next = (next < 0) ? 0 : (backward ? (next - 1 + (int32_t)n) % n : (next + 1) % n);
    nsCOMPtr<nsIDOMNode> cand; list->Item((uint32_t)next, getter_AddRefs(cand));
    nsCOMPtr<nsIDOMElement> ce = do_QueryInterface(cand);
    if (!ce) continue;
    bool dis = false, ro = false;
    ce->HasAttribute(NS_LITERAL_STRING("disabled"), &dis);
    ce->HasAttribute(NS_LITERAL_STRING("readonly"), &ro);
    if (!dis && !ro) { found = true; break; }
  }
  if (!found) return;
  nsCOMPtr<nsIDOMNode> nnode; list->Item((uint32_t)next, getter_AddRefs(nnode));
  nsCOMPtr<nsIDOMElement> nel = do_QueryInterface(nnode);
  if (!nel) return;
  mChrome->mFocusedEditable = nel;
  nsCOMPtr<nsIDOMHTMLElement> he = do_QueryInterface(nel);
  if (he) he->Focus();
  ActivateEditorCaret();   // keep the caret painting on the newly-focused field
  // F-245 (same class as F-225 for taps): Focus() may fail (CSS-hidden field) or a focus handler
  // may redirect focus elsewhere. Reconcile the edit target with the element ACTUALLY focused: keep it
  // if it is another text control, but if focus landed on a NON-text control (a button/checkbox a
  // handler moved to), clear the target and stop — typing must not silently mutate the old, unfocused
  // field (Codex F-270/F-292).
  {
    nsCOMPtr<nsIFocusManager> fm = do_GetService("@mozilla.org/focus-manager;1");
    if (fm) {
      nsCOMPtr<nsIDOMElement> foc; fm->GetFocusedElement(getter_AddRefs(foc));
      foc = edHostControl(foc);
      if (foc && foc != nel) {
        if (edIsTextInput(foc)) { mChrome->mFocusedEditable = foc; nel = foc; }
        else {
          // Tab landed focus on a non-text control: clear the target AND lower the VKB (no editable to
          // type into) instead of leaving the keyboard raised over a dead target (Codex F-326).
          mChrome->mFocusedEditable = nullptr;
          mEditorFocused = false; mEditorFieldType = 0; mEditorFocusDirty = true;
          return;
        }
      }
    }
  }
  int32_t vlen = 0; { nsAutoString vv; if (edGetValue(nel, vv)) vlen = (int32_t)vv.Length(); }
  edSetCaret(nel, vlen);   // caret at end of the newly-focused field
}

// Make the editor caret actually PAINT. The offscreen embedding starts "deactivated", so even a
// focused editable draws no caret (the caret positions correctly — GetSelectionStart is right —
// but nsCaret is only painted for an active, focused window). Activate the browser + focus its
// content window, and disable blink so the caret is a SOLID bar (the offscreen refresh driver
// does not tick a blink reliably, which would otherwise leave the caret invisible most of the time).
void GoannaRenderPage::ActivateEditorCaret() {
  if (!mChrome) return;
  nsCOMPtr<nsIWebBrowserFocus> focus = do_QueryInterface(mChrome->mBrowser);
  if (focus) {
    focus->Activate();
    nsCOMPtr<mozIDOMWindowProxy> win;
    mChrome->mBrowser->GetContentDOMWindow(getter_AddRefs(win));
    if (win) focus->SetFocusedWindow(win);
  }
  nsCOMPtr<nsIPrefBranch> pb = do_GetService("@mozilla.org/preferences-service;1");
  if (pb) { pb->SetIntPref("ui.caretBlinkTime", 0); pb->SetIntPref("ui.caretWidth", 2); }
}

bool GoannaRenderPage::HasFocusedEditable() const {
  return mChrome && mChrome->mFocusedEditable;
}

// A movie that holds the keys (its <embed>/<object> focused, as a tap on it leaves it): Ctrl+F is the movie's, not the
// card's (cavekit-flash.md R5: with the movie engaged the card acts on no key; the inspector's review, 2026-11-21,
// F-009). GetDisplayedType, a plain attribute read, not hasRunningPlugin (its caller check SIGSEGVs with no script on
// the stack: see the plugin rects' walk).
bool GoannaRenderPage::FocusedIsPlugin() const {
  nsCOMPtr<nsIFocusManager> fm = do_GetService("@mozilla.org/focus-manager;1");
  if (!fm) return false;
  nsCOMPtr<nsIDOMElement> el;
  if (NS_FAILED(fm->GetFocusedElement(getter_AddRefs(el))) || !el) return false;
  nsCOMPtr<nsIObjectLoadingContent> olc = do_QueryInterface(el);
  if (!olc) return false;
  uint32_t displayed = 0;
  return NS_SUCCEEDED(olc->GetDisplayedType(&displayed)) && displayed == nsIObjectLoadingContent::TYPE_PLUGIN;
}

// The keyboard went away with a field still focused: the field gives up the focus, so no caret is
// left in a page the keyboard no longer serves (the owner, 2026-10-12: "when the keyboard is closed
// in about:addons the cursor in the search panel is still there").
// Runs page script (blur, focusout): called from the guarded pump only, never from a socket
// callback (inspector 2026-10-12, round 21).
void GoannaRenderPage::BlurFocusedEditable() {
  if (!mChrome || !mChrome->mFocusedEditable) return;
  nsCOMPtr<nsIFocusManager> fm = do_GetService("@mozilla.org/focus-manager;1");
  nsCOMPtr<mozIDOMWindowProxy> win;
  mChrome->mBrowser->GetContentDOMWindow(getter_AddRefs(win));
  // A focus or blur the listener saw earlier (a change handler run just before this) is merged now,
  // so the flag tested below says whether it saw THIS blur.
  PollEngineFocus();
  if (fm && win) fm->ClearFocus(win);
  // The engine's blur listener (on the top document) takes it from here: it clears the type target
  // and lowers the editor state through PollEngineFocus — or sees a handler put the focus back, and
  // keeps both. A field it cannot see (in a frame) is cleared here, and the shell told.
  if (mChrome && !mChrome->mEngineFocusEvent) {
    mChrome->mFocusedEditable = nullptr;
    if (mEditorFocused) { mEditorFocused = false; mEditorFieldType = 0; mEditorFocusDirty = true; }
  }
}

bool GoannaRenderPage::GetScrollXY(int* x, int* y, bool flushLayout) {
  if (!mChrome) return false;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return false;
  int32_t sx = 0, sy = 0;
  if (NS_FAILED(u->GetScrollXY(flushLayout, &sx, &sy))) return false;
  if (x) *x = sx; if (y) *y = sy;
  return true;
}

void GoannaRenderPage::SetZoom(double zoom) {
  if (!mChrome || zoom <= 0.0) return;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return;
  // Pinch/fit zoom is a pure RENDER magnification applied in the offscreen capture:
  // JihadRenderDocument scales the gfxContext by mRenderZoom and renders the 1/zoom-reduced
  // visible region so it fills the device buffer. The engine layout viewport is LEFT at the
  // window width (device-width) — NO reflow, NO SetFullZoom, NO SetResolution — so content
  // size is stable and the old landscape 1.333 fit-zoom feedback loop cannot arm (keeps the
  // rotation fix intact). SetResolution/SetFullZoom were both wrong here: RenderDocument's
  // internal scale (AppUnitsPerDevPixel/AppUnitsPerCSSPixel) counteracts an engine zoom, so
  // they shrank the capture into a 1/zoom quadrant with the rest white ("things get cut off",
  // device test 2026-07-27). renderedX/Y + contentZoom keep the adapter composite at inv==1.
  (void)ds;
  mRenderZoom = (zoom > 0.0) ? zoom : 1.0;
  // the offered form values are drawn in the page, so they are sized by this zoom to stay a finger tall (T-679)
  if (mRenderZoom != mFormFillZoom) {
    char zb[32]; snprintf(zb, sizeof zb, "%.4f", mRenderZoom);
    if (NotifyChrome("jihad-render-zoom", zb)) mFormFillZoom = mRenderZoom;
  }
  // Zoom doesn't resize the native window, so nudge a repaint to refresh readback.
  nsCOMPtr<nsIBaseWindow> bw = do_QueryInterface(mChrome->mBrowser);
  if (bw) bw->Repaint(true);
}

int GoannaRenderPage::SetPluginSpotlight(bool on, int left, int top, int right, int bottom) {
  // POLICY 2026-08-10 — DELIVERY IS OFF BY DEFAULT, and that MATCHES STOCK.
  //
  // Flash routes npPalmSpotlightStartEvent(11) into its npPalmSetFullScreenEvent(6) handler
  // (jump table libflashplayer.so 0x44e0c) and takes the fullscreen render-target branch,
  // which ends at PIpcClient("sysmgr", "com.palm.app.flash.fullscreen") — a channel this
  // embedding does not provide. The child faults and the instance stays dead until the page
  // reloads. Stock isis delivered nothing here either: ref-BrowserServer/Src/BrowserPage.cpp
  // pluginSpotlightStart/End are both wholly inside #ifdef FIXME_QT, and the adapter's scrim
  // painter is commented out in ref AND here. The only real effect of stock spotlight in this
  // port is the adapter's gesture gating, which is client-side and untouched by this.
  //
  // It is NOT unreachable in normal use, either — the stock Mojo WebView widget turns a
  // long-press over <object>/<embed> into setSpotlight, and the Mojo variant uses that widget
  // unmodified. That path is broken today only by the unimplemented element-info stub, so
  // this gate is what actually keeps it safe.
  //
  // Kept wired and testable rather than deleted: run the daemon with JIHAD_PLUGIN_SPOTLIGHT=1
  // to reproduce the crash or to try a plugin that handles the event properly.
  // Returns -1, not 0, so the caller can tell "we suppressed it" from "nothing was listening".
  static const bool kDeliver = getenv("JIHAD_PLUGIN_SPOTLIGHT") != nullptr;
  if (!kDeliver) return -1;
  // Weak symbol: an older libxul simply has no spotlight entry point, and the frozen YAP
  // commands stay no-ops rather than the daemon failing to load.
  if (!jihad_plugin_palm_spotlight) return 0;
  return jihad_plugin_palm_spotlight(on ? 1 : 0, left, top, right, bottom);
}

bool GoannaRenderPage::CollectPluginRects(std::vector<PluginRect>* out) {
  if (!out || !mChrome) return false;
  out->clear();

  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return false;
  nsCOMPtr<nsIContentViewer> cv; ds->GetContentViewer(getter_AddRefs(cv));
  if (!cv) return false;
  nsCOMPtr<nsIDOMDocument> doc; cv->GetDOMDocument(getter_AddRefs(doc));
  if (!doc) return false;

  nsCOMPtr<nsIDOMNodeList> nodes;
  doc->QuerySelectorAll(NS_LITERAL_STRING("embed,object,applet"), getter_AddRefs(nodes));
  if (!nodes) return true;   // a document with no plugin elements is a success, not a failure

  // One window-utils for the whole sweep; it is the only route to a non-flushing rect.
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  uint32_t n = 0; nodes->GetLength(&n);
  for (uint32_t i = 0; i < n; ++i) {
    nsCOMPtr<nsIDOMNode> node; nodes->Item(i, getter_AddRefs(node));
    if (!node) continue;

    // The gate. Palm's own host queried the
    // plugin for npPalmIsInteractive (NPPVariable 10005) in platformStart and emitted a rect
    // only if the plugin said yes. We cannot ask that here — the daemon has no route to the
    // plugin's NPP_GetValue, which lives in another process behind the NPAPI boundary — so
    // this gates on the element DISPLAYING AS A PLUGIN instead. That is a deliberate superset:
    // a plugin that would have answered "not interactive" also gets a rect, and the only
    // consequence is that a drag over it is handed to the plugin rather than panning the
    // card. Recorded rather than hidden, because it is a real divergence from stock.
    // (The device's Flash answers npPalmIsInteractive = true, so for the plugin this
    // criterion exists for, the two gates agree.)
    // DisplayedType(), NOT hasRunningPlugin — and this is a trap worth naming, because the
    // obvious call crashes the daemon. nsObjectLoadingContent::GetHasRunningPlugin opens with
    // NS_ENSURE_TRUE(nsContentUtils::IsCallerChrome()), which reaches SubjectPrincipal() ->
    // ScriptSettingsStack::Top(); with no script on the stack — which is exactly the daemon's
    // situation, calling in from C++ on the tick — Top() is null and it SIGSEGVs at address 0.
    // Measured on device: `FATAL SIGNAL sig=0xb faultaddr=0x0`, pc resolving to
    // nsContentUtils::SubjectPrincipal (nsContentUtils.cpp:3005), once per tick, an endless
    // respawn loop. GetDisplayedType is a plain attribute read with no caller check, and
    // TYPE_PLUGIN means the element resolved to a plugin and is displaying as one — the same
    // thing this needs to know.
    nsCOMPtr<nsIObjectLoadingContent> olc = do_QueryInterface(node);
    if (!olc) continue;
    uint32_t displayed = 0;
    if (NS_FAILED(olc->GetDisplayedType(&displayed)) ||
        displayed != nsIObjectLoadingContent::TYPE_PLUGIN) {
      continue;
    }

    nsCOMPtr<nsIDOMElement> el = do_QueryInterface(node);
    if (!el) continue;
    // getBoundsWithoutFlushing, NOT getBoundingClientRect — and this one is load-bearing.
    // getBoundingClientRect forces a layout flush, and forcing one from the daemon's tick
    // reflows the plugin frame, which tears down and reallocates the plugin's async surface
    // underneath the child. The child's Piranha context cache then holds a PGSurface wrapping
    // a mapping that is no longer the right size, and the next draw writes off the end of it.
    // Measured on device: the plugin child died with `FAULT sig=7` (SIGBUS) at buf+0x40000
    // on a 0x4B000-byte 320x240 surface, once per load, with two `piranha ctx` reallocations
    // logged immediately before — and the same run with the collector disabled
    // (JIHAD_NO_PLUGIN_RECTS=1) kept the child alive with zero faults. A rect is worth
    // nothing if reading it kills the plugin it describes.
    nsCOMPtr<nsIDOMClientRect> r;
    if (u) {
      u->GetBoundsWithoutFlushing(el, getter_AddRefs(r));
    }
    if (!r) continue;

    PluginRect pr;
    pr.key = el.get();
    r->GetLeft(&pr.left); r->GetTop(&pr.top);
    r->GetWidth(&pr.width); r->GetHeight(&pr.height);
    // display:none, or not laid out yet. An empty rect would be a permanent dead zone in
    // the adapter's arbitration, which never clears these maps on its own.
    if (pr.width <= 0 || pr.height <= 0) continue;
    out->push_back(pr);
  }
  return true;
}

uint32_t GoannaRenderPage::CanvasBackgroundARGB() {
  if (!mChrome) return 0;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return 0;
  nsCOMPtr<nsIPresShell> ps = ds->GetPresShell();
  if (!ps) return 0;
  const nscolor c = ps->GetCanvasBackground();
  if (NS_GET_A(c) != 255) return 0;
  return 0xff000000u | ((uint32_t)NS_GET_R(c) << 16) | ((uint32_t)NS_GET_G(c) << 8) | (uint32_t)NS_GET_B(c);
}

bool GoannaRenderPage::CollectVideoControlRects(std::vector<PluginRect>* out, float aStripCss) {
  if (!out || !mChrome) return false;
  out->clear();
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return false;
  nsCOMPtr<nsIContentViewer> cv; ds->GetContentViewer(getter_AddRefs(cv));
  if (!cv) return false;
  nsCOMPtr<nsIDOMDocument> doc; cv->GetDOMDocument(getter_AddRefs(doc));
  if (!doc) return false;
  nsCOMPtr<nsIDOMNodeList> nodes;
  doc->QuerySelectorAll(NS_LITERAL_STRING("video[controls]"), getter_AddRefs(nodes));
  if (!nodes) return true;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  uint32_t n = 0; nodes->GetLength(&n);
  for (uint32_t i = 0; i < n; ++i) {
    nsCOMPtr<nsIDOMNode> node; nodes->Item(i, getter_AddRefs(node));
    nsCOMPtr<nsIDOMElement> el = do_QueryInterface(node);
    if (!el || !u) continue;
    nsCOMPtr<nsIDOMClientRect> r;
    u->GetBoundsWithoutFlushing(el, getter_AddRefs(r));   // no layout flush from the tick (see CollectPluginRects)
    if (!r) continue;
    PluginRect pr;
    pr.key = el.get();
    float top = 0, h = 0;
    r->GetLeft(&pr.left); r->GetTop(&top); r->GetWidth(&pr.width); r->GetHeight(&h);
    if (pr.width <= 0 || h <= 0) continue;
    const float strip = h < 2 * aStripCss ? h : aStripCss;
    pr.top = top + h - strip; pr.height = strip;
    out->push_back(pr);
  }
  return true;
}

bool GoannaRenderPage::GetContentSize(int* w, int* h) {
  if (!mChrome) return false;
  // Flush layout FIRST so the size reflects the current viewport. emitGeometry() calls
  // this right after a Resize (rotation), before the async reflow runs; without the
  // flush GetRootBounds returns the stale pre-reflow width (e.g. 768 portrait). The
  // adapter divides that into the window width for zoom-to-fit, so a stale 768 under a
  // 1024 landscape window yields zoom 1024/768 = 1.333 -> SetFullZoom upscales and the
  // page renders larger than the buffer (tiling/garbled). Flushing makes the width
  // accurate (1024), so the adapter computes zoom 1.0.
  {
    nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
    if (ds) {
      nsCOMPtr<nsIPresShell> ps = ds->GetPresShell();
      if (ps) ps->FlushPendingNotifications(Flush_Layout);
    }
  }
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return false;
  // GetRootBounds returns the root scroll frame's bounds, i.e. the full scrollable
  // document rect (Codex P2): geo_test confirms a 2500px-tall page reports 2500,
  // not the 768px viewport -- so this is the content size, not just the viewport.
  nsCOMPtr<nsIDOMClientRect> r;
  if (NS_FAILED(u->GetRootBounds(getter_AddRefs(r))) || !r) return false;
  float fw = 0.0f, fh = 0.0f;
  r->GetWidth(&fw); r->GetHeight(&fh);
  int cw = (int)(fw + 0.5f), ch = (int)(fh + 0.5f);

  // ...BUT ONLY WHEN THERE IS A ROOT SCROLL FRAME. nsDOMWindowUtils::GetRootBounds computes
  // scrollRange + scrollPort from presShell->GetRootScrollFrameAsScrollable(); when that is
  // null it falls back to the root FRAME's rect, which is the viewport — so it reports
  // "exactly the window" however tall the content really is. Measured on device 2026-08-06 on
  // about:preferences: body 764x1397 inside a 942-tall window, GetRootBounds 942. The adapter
  // decides whether there is anything to scroll from this number, so the page could not be
  // scrolled at all ("I cant scroll down in about:preferences"), and no amount of re-measuring
  // helped because the number was wrong, not stale.
  //
  // documentElement.scrollHeight is the ordinary DOM answer and is correct with or without a
  // root scroll frame, so take whichever is LARGER: never under-report the content, which is
  // the failure that costs scrolling. (Not simply replacing GetRootBounds: it is the measure
  // that geo_test pins, and it stays authoritative wherever it is the bigger of the two.)
  {
    nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
    nsCOMPtr<nsIContentViewer> cv;
    if (ds) ds->GetContentViewer(getter_AddRefs(cv));
    nsCOMPtr<nsIDOMDocument> doc;
    if (cv) cv->GetDOMDocument(getter_AddRefs(doc));
    nsCOMPtr<nsIDOMElement> root;
    if (doc) doc->GetDocumentElement(getter_AddRefs(root));
    // HEIGHT ONLY, deliberately. Width feeds the adapter's zoom-to-fit
    // (mWindow.width / contentWidth), and this project has already measured what a width a few
    // pixels over the window does: a 764-wide body in a 768 window gave mZoomLevel=1.0052, and
    // at inv=0.9948 every blit becomes a nearest-neighbour resample — row shimmer, scroll
    // jitter, and the click map off by 0.5%. scrollWidth counts overflowing/absolutely
    // positioned children, so taking a max on width could reintroduce exactly that on ordinary
    // pages for no benefit: the failure being fixed here is VERTICAL scrolling, and the width
    // floor below already pins width to the window, which is the identity-blit case we want.
    if (root) {
      int32_t sh = 0;
      if (NS_SUCCEEDED(root->GetScrollHeight(&sh)) && sh > ch) ch = sh;
    }
  }
  if (w) *w = cw;
  if (h) *h = ch;
  return true;
}

// The engine is holding back the first paint of a document (its stylesheets are still loading, or
// the initial-paint delay has not run out). A browser shows nothing new then; our offscreen
// render does not go through that gate, so it would publish the page UNSTYLED (device 2026-10-07:
// "wikipedia loads as html at first, until I touch the screen").
bool GoannaRenderPage::PaintingSuppressed() {
  if (!mChrome) return false;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  bool sup = false;
  if (!u || NS_FAILED(u->GetPaintingSuppressed(&sup))) return false;
  return sup;
}

bool GoannaRenderPage::GetViewport(double* initialScale, double* minScale,
                                   double* maxScale, int* w, int* h,
                                   bool* userScalable) {
  if (!mChrome) return false;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return false;
  // Only a page that DECLARES a viewport has one to report. The engine answers GetViewportInfo
  // for every document, and for one with no <meta name=viewport> the "initial scale" it returns is
  // not a scale at all: it is "unset" (0) clamped to the engine's minimum, 0.1. Forwarded as the
  // page's initial scale, the Mojo shell's WebView applied it literally — measured on the device
  // 2026-10-01: `metaViewport is=0.1 ... 980x1271`, the widget sized its node to a tenth of the
  // page (76x99) and every page without a viewport tag drew as a thumbnail in the corner. The
  // stock BrowserServer sends this message only for a page that carries the tag.
  if (mWidth <= 0 || mHeight <= 0) return false;
  nsAutoString declared;
  if (NS_FAILED(u->GetDocumentMetadata(NS_LITERAL_STRING("viewport"), declared)) || declared.IsEmpty())
    return false;
  double dz = 1.0, mn = 1.0, mx = 1.0;
  bool allow = true, autoSize = true;
  uint32_t vw = 0, vh = 0;
  if (NS_FAILED(engine_calls::ViewportInfo(u, (uint32_t)mWidth, (uint32_t)mHeight,
                                           &dz, &allow, &mn, &mx, &vw, &vh, &autoSize)))
    return false;
  // A tag that names a width but no initial-scale comes back the same way (unset, clamped to the
  // minimum). What that means is "fit the declared width", so say so.
  if (dz <= mn * 1.001 && vw > 0) {
    double fit = (double)mWidth / (double)vw;
    if (fit > dz) dz = fit;
    if (dz > mx) dz = mx;
  }
  // A tag that names no maximum-scale gets the engine's own default, 10. The card's adapter caps
  // every zoom at what this message says (BrowserAdapter kMaxZoom 4.0 applies only when no message
  // came), so desktop Wikipedia's `width=1120` let a double tap zoom to 6.2 and a pinch to 10 —
  // the owner's "areas turn grey" (2026-10-18; reproduced with the emulated finger 2026-10-24,
  // T-524: the GPU path published empty frames at 6.2). The stock browser never went past its
  // adapter's 4.0 without a declared maximum; say the same.
  if (declared.Find(NS_LITERAL_STRING("maximum-scale"), true) < 0 && mx > 4.0) mx = 4.0;
  // T-644 (2026-11-11): "Allow zoom on every page" (jihad.zoom.allowEveryPage, on by default). A page's
  // user-scalable=no and its maximum-scale are not taken as a refusal of the user's pinch and double tap
  // (Pale Moon's and Fennec's browser.ui.zoom.force-user-scalable; Safari and Chrome ignore both too). The
  // message's shape is the contract's, so the adapter is told through the scale range it already caps every
  // zoom at: on, the range is opened to the 4.0 of a page with no declared maximum (after the initial scale
  // above was worked out from the page's own limits, so the page opens as it always did); off, a page that
  // says no gets a range of one value, its initial scale (what user-scalable=no means, and what the engine's
  // own mobile front ends make of it). userScalable itself stays the page's word: the adapter passes a
  // finger's moves to a page that fits the card and says no (a map, a game), and that must not change.
  bool zoomEveryPage = true;
  {
    nsCOMPtr<nsIPrefBranch> pb = do_GetService("@mozilla.org/preferences-service;1");
    if (pb) pb->GetBoolPref("jihad.zoom.allowEveryPage", &zoomEveryPage);
  }
  // "Says no" is user-scalable=no, or a maximum-scale that leaves nothing above the initial scale (the
  // commoner way to lock a page: `initial-scale=1, maximum-scale=1`). A page that declares a range one can
  // zoom in keeps its own maximum (Fennec drops every declared limit; that is one line here if wanted).
  const bool zoomLocked = !allow || mx <= dz * 1.01;
  if (zoomEveryPage && zoomLocked && mx < 4.0) mx = 4.0;
  // T-524 (2026-10-24): what the GPU path paints in full. Above a resolution of about 4096 / the
  // layout viewport's larger side the frames lose their right part and then everything (desktop
  // Wikipedia, laid out 1116x1374: full at 2.99, the right 45% white at 3.49, empty at 4.0; with the
  // resolution held at 2.9 still white above 3.0 — the limit is the compositor's, in a container the
  // size of the layout viewport at the resolution, T-527's). A page laid out at the card's width keeps
  // its 4.0 (4000 / 942 = 4.2). The adapter caps a pinch and a double tap at this maximum.
  if (mGpu) {
    // the declared size is what the layout viewport will be (this message goes out before T-499's
    // layout viewport is applied, so LayoutWidth() still says the card here)
    const double side = std::max((double)std::max(vw, vh),
                                 (double)std::max(LayoutWidth(), mLayoutH ? mLayoutH : mHeight));
    const double gpuMax = side > 0.0 ? 4000.0 / side : mx;
    if (gpuMax < mx) mx = gpuMax > 1.5 ? gpuMax : 1.5;
  }
  if (dz > mx) dz = mx;
  if (!zoomEveryPage && !allow) { mn = dz; mx = dz; }   // T-644: the page's refusal, kept (see above)
  if (initialScale) *initialScale = dz;
  if (minScale) *minScale = mn;
  if (maxScale) *maxScale = mx;
  if (w) *w = (int)vw;
  if (h) *h = (int)vh;
  if (userScalable) *userScalable = allow;
  return true;
}

// Reset per-load state before any navigation so a prior load's completion/failure
// never bleeds into the next one (Codex P1). Called from every nav entry point.
void GoannaRenderPage::BeginLoad() {
  if (!mChrome) return;
  SyncScriptGate();   // a JavaScript switch made on about:preferences takes hold with this load
  mChrome->mDone = false;
  mChrome->mLoadFailed = false;
  mChrome->mRedirected = false;
  mChrome->mCertError = false;
  mChrome->mCertFlagsValid = false;
  mChrome->mCertUntrusted = mChrome->mCertDomainMismatch = mChrome->mCertTimeInvalid = false;
  mChrome->mProgrammaticLoad = true;   // this load is command-initiated, not a link
  mChrome->mEndedInHandoff = false;    // T-711: an earlier load's handoff is not this one's end
  mChrome->mProgressPct = 0;           // fresh progress for the new load (isis resets its bar too)
  mChrome->mUserInteracted = false;    // Atlas autofocus gate: new page, no tap yet
  // A navigation drops any pending <select> popup: its element belongs to the outgoing page.
  mSelectPopupPending = false; SetSelectPopupEl(nullptr);
  // Drop the focus listener NOW, not at the next completion — the listener pair holds a strong
  // ref to the OLD document (chrome -> doc -> listener -> chrome cycle), which would pin the
  // outgoing page's whole content tree for the duration of a slow load, exactly when a 512 MB
  // device is tightest (inspector P3). VKB lowering on nav is handled by ClearEditorFocus, not
  // by the dying page's blur.
  if (mChrome->mFocusListenTarget) {
    mChrome->mFocusListenTarget->RemoveEventListener(NS_LITERAL_STRING("focus"), mChrome, true);
    mChrome->mFocusListenTarget->RemoveEventListener(NS_LITERAL_STRING("blur"), mChrome, true);
    mChrome->mFocusListenTarget = nullptr;
  }
  mChrome->mErrorStatus = NS_OK;
  mChrome->mFailedUrl.Truncate();
  mChrome->mCertHost.Truncate();
  mChrome->mCertCert = nullptr;
  mChrome->mFocusedEditable = nullptr;   // the marked field belongs to the old document
  mChrome->mHeldEditable = nullptr;      // and the one a hold was on (T-691)
}

bool GoannaRenderPage::LoadUrl(const char* url, const char* referrer, uint32_t referrerPolicy, bool fromPage) {
  if (!mChrome) return false;
  // Force PSM/NSS (TLS) to construct on THIS main thread before the load. Necko
  // otherwise lazily constructs nsNSSComponent from the socket-transport thread on the
  // first https:// request, and its ctor MOZ_RELEASE_ASSERT(NS_IsMainThread()) crashes
  // the daemon ("loads forever"). PSM isn't registered yet at engine-init time, but it
  // is by first navigation, so do it here (idempotent — returns the singleton after).
  // The first time it is up, components/jihadCerts.js is told, so the certificates it adds
  // (webOS's, the Relay's when chosen) are trusted before this load makes its first connection.
  static bool sNssAnnounced = false;
  if (jihad_init_nss() && !sNssAnnounced) {
    sNssAnnounced = true;
    NotifyChromeGlobal("jihad-nss-ready", "");
  }
  nsCOMPtr<nsIWebNavigation> nav = do_QueryInterface(mChrome->mBrowser);
  if (!nav) return false;
  // Pin the browser identity: a non-empty docShell customUserAgent is returned
  // directly by Navigator::GetUserAgent (ahead of nsHttpHandler), so navigator.userAgent
  // reflects JIHAD_USER_AGENT reliably. general.useragent.override alone did not stick
  // for navigator.userAgent under XRE_InitEmbedding (the loose goanna.js prefs file
  // isn't loaded by a bare embedder). Set per-load: the attribute lives on the docShell
  // and survives same-docShell navigations, but re-applying is cheap and covers a fresh
  // content window. Also drives the network User-Agent header for this docShell's loads.
  BeginLoad();
  // Scheme fixup: a bare host like "whatismybrowser.com" has no scheme, and nav->LoadURI
  // needs one or the load silently fails (no load-done, blank page). Prepend http:// unless
  // it already has a scheme or is an internal pseudo-scheme (about:/data:/etc). The app's
  // URL bar should do this too, but the daemon must be robust to a schemeless URL.
  std::string fixed(url ? url : "");
  if (!fixed.empty() && fixed.find("://") == std::string::npos &&
      fixed.compare(0, 6, "about:") != 0 && fixed.compare(0, 5, "data:") != 0 &&
      fixed.compare(0, 11, "javascript:") != 0 && fixed.compare(0, 7, "mailto:") != 0 &&
      fixed.compare(0, 5, "file:") != 0 && fixed.compare(0, 4, "tel:") != 0) {
    fixed = "http://" + fixed;
  }
  // Pin the browser identity via the docShell customUserAgent (returned by Navigator::GetUserAgent
  // ahead of nsHttpHandler, so navigator.userAgent is reliable). For a domain with a per-domain UA
  // override, use THAT UA so navigator.userAgent matches the request header the observer sends —
  // otherwise client-side UA gating (e.g. google's JS) sees a stale FF52 while the server saw FF71
  // (Codex F-240). Otherwise the standard JIHAD_USER_AGENT.
  {
    const char* domUa = JihadPerDomainUaForUrl(fixed.c_str());
    nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
    if (ds) ds->SetCustomUserAgent(NS_ConvertUTF8toUTF16(domUa ? domUa : JIHAD_USER_AGENT));
  }
  NS_ConvertUTF8toUTF16 u(fixed.c_str());
  // A re-driven content navigation carries the page it came from as the referrer, as the
  // engine's own load would have (device 2026-10-06: a same-origin location.href navigation
  // reached the server with NO Referer, because the re-drive was a plain programmatic load).
  // The referrer policy prefs (network.http.sendRefererHeader, trimming, spoofing) still
  // apply — necko reads them when it builds the header from this URI.
  nsCOMPtr<nsIURI> ref;
  if (referrer && *referrer) {
    nsCOMPtr<nsIIOService> ios = do_GetService("@mozilla.org/network/io-service;1");
    if (ios) ios->NewURI(nsDependentCString(referrer), nullptr, nullptr, getter_AddRefs(ref));
  }
  // A load the PAGE started (a re-drive) carries the page's principal — the one the last
  // TakeLinkClicked / TakeClickNav handed over; a load the USER started (typed, home, a card
  // command) carries none, which docshell treats as the system's, as it always has. Without a
  // principal for a page load, fail closed to the current page's origin: the URI as referrer
  // (docshell makes the principal from it) with the no-referrer policy (no header is sent).
  nsCOMPtr<nsIPrincipal> trigger;
  bool history = false;
  if (mChrome) {
    if (fromPage) { trigger = mChrome->mNextTrigger; history = mChrome->mNextIsHistory; }
    mChrome->mNextTrigger = nullptr; mChrome->mNextIsHistory = false;
  }
  if (fromPage && !history && !trigger && !ref) {
    std::string cur = CurrentUri();
    if (!cur.empty()) {
      nsCOMPtr<nsIIOService> ios = do_GetService("@mozilla.org/network/io-service;1");
      if (ios) ios->NewURI(nsDependentCString(cur.c_str()), nullptr, nullptr, getter_AddRefs(ref));
      referrerPolicy = nsIHttpChannel::REFERRER_POLICY_NO_REFERRER;
    }
  }
  const uint32_t loadFlags = mNextLoadReplaces ? (uint32_t)nsIWebNavigation::LOAD_FLAGS_REPLACE_HISTORY : (uint32_t)nsIWebNavigation::LOAD_FLAGS_NONE;
  mNextLoadReplaces = false;
  return NS_SUCCEEDED(engine_calls::LoadURI(nav, u.get(), loadFlags, ref,
                                            ref ? referrerPolicy : nsIHttpChannel::REFERRER_POLICY_DEFAULT,
                                            trigger));
}

// ── The stall sampler (diagnosis only; $JIHAD_STALL_SAMPLER=<ms>, 2026-10-16) ───────────────────
//
// The tick log says a stall is in the pump (work max=40891 pump avg=40614 paint avg=277 on
// GitLab), and the pump is one NS_ProcessNextEvent at a time — a single event (a script, a
// reflow, a collection) can hold the thread for forty seconds. This engine build has no Gecko
// profiler (tools/profiler: no objects), so: a thread that, once the current event has run
// longer than the threshold, sends SIGPROF to the main thread every 10 ms; the handler records
// the program counter (the leaf, no unwinding — robust on ARM, and the leaf names the work:
// parser, JIT compiler, GC, cycle collector, style, reflow, paint, interpreter, JIT code).
// After the event: one summary line in the log (per module), and every sample as
// module+offset appended to /tmp/jihad-stall.txt, which tools/host/stall-resolve.py turns into
// function names and buckets with the unstripped libxul and the toolchain's addr2line.
// Signal-safe by construction: the handler touches an array and two atomics; dladdr runs on the
// main thread afterwards.
#include <signal.h>
#include <pthread.h>
#include <ucontext.h>
#include <sys/time.h>
#include <dlfcn.h>
#include <atomic>
#include <algorithm>
#include <vector>
namespace {
const int kStallSamplesMax = 8192;              // 82 s of a stall at 10 ms; a longer one is truncated
static std::atomic<long> gStallEventStartMs{0}; // 0 = no event running
static std::atomic<int>  gStallSampleCount{0};
static uintptr_t         gStallSamples[kStallSamplesMax];
// T-576 (2026-11-23): with each sample, the words of the stack that point into libxul's code (the link register
// first): a sample standing in pthread_cond_timedwait says nothing of who waits, and these are its callers and
// whatever older frames left there. To /tmp/jihad-stall-stacks.txt, as libxul offsets, for addr2line.
const int kStallStackWords = 10;
static uintptr_t         gStallStack[kStallSamplesMax][kStallStackWords];
static uintptr_t         gStallXulLo = 0, gStallXulHi = 0;
static pthread_t         gStallMainThread;
static int               gStallThresholdMs = 0;
static int               gStallCount = 0;
static long StallNowMs() { struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return ts.tv_sec * 1000L + ts.tv_nsec / 1000000; }
static void StallOnProf(int, siginfo_t*, void* aCtx) {
  ucontext_t* uc = static_cast<ucontext_t*>(aCtx);
  // the program counter by architecture: the device is ARM; the desktop tests build this file on
  // x86_64 (T-387), where the sampler is not used but must compile
#if defined(__arm__)
  uintptr_t pc = static_cast<uintptr_t>(uc->uc_mcontext.arm_pc);
#elif defined(__x86_64__)
  uintptr_t pc = static_cast<uintptr_t>(uc->uc_mcontext.gregs[REG_RIP]);
#else
  uintptr_t pc = 0; (void)uc;
#endif
  int n = gStallSampleCount.fetch_add(1);
  if (n < kStallSamplesMax) gStallSamples[n] = pc;
#if defined(__arm__)
  if (n < kStallSamplesMax && gStallXulHi) {
    const uintptr_t* sp = reinterpret_cast<const uintptr_t*>(uc->uc_mcontext.arm_sp);
    const uintptr_t lr = static_cast<uintptr_t>(uc->uc_mcontext.arm_lr);
    int k = 0;
    if (lr >= gStallXulLo && lr < gStallXulHi) gStallStack[n][k++] = lr;
    for (int i = 0; i < 700 && k < kStallStackWords; i++) {
      const uintptr_t w = sp[i];
      if (w >= gStallXulLo && w < gStallXulHi && (!k || gStallStack[n][k - 1] != w)) gStallStack[n][k++] = w;
    }
    while (k < kStallStackWords) gStallStack[n][k++] = 0;
  }
#endif
}
static void* StallSamplerThread(void*) {
  for (;;) {
    usleep(10000);
    long s = gStallEventStartMs.load();
    if (s && StallNowMs() - s >= gStallThresholdMs) pthread_kill(gStallMainThread, SIGPROF);
  }
  return nullptr;
}
}  // namespace

void JihadStallSamplerInit() {
  const char* e = getenv("JIHAD_STALL_SAMPLER");
  if (!e || !*e) return;
  gStallThresholdMs = atoi(e);
  if (gStallThresholdMs <= 0) return;
  gStallMainThread = pthread_self();
  if (FILE* m = fopen("/proc/self/maps", "r")) {   // libxul's code: the first r-xp mapping of it
    char line[512];
    while (fgets(line, sizeof line, m)) {
      unsigned long lo = 0, hi = 0; char perms[8] = "";
      if (strstr(line, "libxul.so") && sscanf(line, "%lx-%lx %7s", &lo, &hi, perms) == 3 && perms[2] == 'x') { gStallXulLo = lo; gStallXulHi = hi; break; }
    }
    fclose(m);
  }
  struct sigaction sa; memset(&sa, 0, sizeof(sa));
  sa.sa_sigaction = StallOnProf; sa.sa_flags = SA_SIGINFO | SA_RESTART; sigemptyset(&sa.sa_mask);
  sigaction(SIGPROF, &sa, nullptr);
  pthread_t t;
  if (pthread_create(&t, nullptr, StallSamplerThread, nullptr) == 0) pthread_detach(t);
  fprintf(stderr, "[jihad-bs] stall sampler on: an event longer than %d ms is sampled every 10 ms (the pc); samples to /tmp/jihad-stall.txt\n", gStallThresholdMs);
}
static inline void JihadStallEventBegin() {
  if (!gStallThresholdMs) return;
  gStallSampleCount.store(0);
  gStallEventStartMs.store(StallNowMs());
}
static void JihadStallEventEnd() {
  if (!gStallThresholdMs) return;
  long s = gStallEventStartMs.exchange(0);
  if (!s) return;
  int n = gStallSampleCount.load();
  if (n <= 0) return;
  long ms = StallNowMs() - s;
  if (n > kStallSamplesMax) n = kStallSamplesMax;
  ++gStallCount;
  // per-module histogram for the log; every sample to the file
  struct Mod { const char* name; uintptr_t base; int count; };
  std::vector<Mod> mods;
  FILE* f = fopen("/tmp/jihad-stall.txt", "a");
  // T-604: the event's end on the timeline's clock (wall-clock ms), so a window (the page at rest) can be read alone
  struct timeval tvw; gettimeofday(&tvw, nullptr);
  if (f) fprintf(f, "stall %d: %ld ms, %d samples, at t=%lld\n", gStallCount, ms, n, (long long)tvw.tv_sec * 1000 + tvw.tv_usec / 1000);
  int jit = 0;
  for (int i = 0; i < n; i++) {
    Dl_info di; memset(&di, 0, sizeof(di));
    if (dladdr(reinterpret_cast<void*>(gStallSamples[i]), &di) && di.dli_fname) {
      const char* nm = strrchr(di.dli_fname, '/'); nm = nm ? nm + 1 : di.dli_fname;
      uintptr_t off = gStallSamples[i] - reinterpret_cast<uintptr_t>(di.dli_fbase);
      if (f) fprintf(f, "%s+0x%lx\n", nm, static_cast<unsigned long>(off));
      bool found = false;
      for (auto& m : mods) if (m.base == reinterpret_cast<uintptr_t>(di.dli_fbase)) { m.count++; found = true; break; }
      if (!found) mods.push_back({nm, reinterpret_cast<uintptr_t>(di.dli_fbase), 1});
    } else {
      ++jit;
      if (f) fprintf(f, "jit+0x%lx\n", static_cast<unsigned long>(gStallSamples[i]));
    }
  }
  if (f) fclose(f);
  if (gStallXulHi) {
    if (FILE* g = fopen("/tmp/jihad-stall-stacks.txt", "a")) {
      fprintf(g, "stall %d: %ld ms, %d samples\n", gStallCount, ms, n);
      for (int i = 0; i < n; i++) {
        Dl_info di; memset(&di, 0, sizeof(di));
        const char* nm = "?"; unsigned long off = 0;
        if (dladdr(reinterpret_cast<void*>(gStallSamples[i]), &di) && di.dli_fname) {
          nm = strrchr(di.dli_fname, '/'); nm = nm ? nm + 1 : di.dli_fname;
          off = static_cast<unsigned long>(gStallSamples[i] - reinterpret_cast<uintptr_t>(di.dli_fbase));
        }
        fprintf(g, "%s+0x%lx <", nm, off);
        for (int k = 0; k < kStallStackWords && gStallStack[i][k]; k++) fprintf(g, " 0x%lx", static_cast<unsigned long>(gStallStack[i][k] - gStallXulLo));
        fprintf(g, "\n");
      }
      fclose(g);
    }
  }
  std::sort(mods.begin(), mods.end(), [](const Mod& a, const Mod& b) { return a.count > b.count; });
  std::string line;
  for (size_t i = 0; i < mods.size() && i < 6; i++) {
    char b[160]; snprintf(b, sizeof(b), "%s %d%%, ", mods[i].name, mods[i].count * 100 / n); line += b;
  }
  if (jit) { char b[64]; snprintf(b, sizeof(b), "JIT code %d%%", jit * 100 / n); line += b; }
  fprintf(stderr, "[jihad-bs] stall %d: an event ran %ld ms, %d samples: %s\n", gStallCount, ms, n, line.c_str());
}

// The sampler over a stretch that is not one of the engine's events (T-576, 2026-11-23: the pump's own work before
// those events, where a tap held the main thread 140 ms): the same begin and end as around NS_ProcessNextEvent.
void JihadStallBracket(bool begin) { if (begin) JihadStallEventBegin(); else JihadStallEventEnd(); }

// Drain the engine's ready work and RETURN. This is the tick's pump, and it exists because
// PumpFor's contract is the opposite one: PumpFor SPENDS its budget, g_usleep(1000)ing between
// events so that a test waiting on a load keeps the engine running for the full duration.
//
// On this device that sleep is the single most expensive thing in the frame path. A 1 ms sleep
// really costs ~3 ms here (CONFIG_HZ=100 with hrtimers, on a loaded 1.2 GHz ARM), so PumpFor(4)
// measured 12 ms of a 16 ms tick with the page idle — device-measured 2026-08-10, tick work
// avg=12 of which pump avg=12 and paint avg=0. The tick was therefore WORK-bound, not
// timer-bound: its period sat at 26-28 ms instead of 16, and since a frame can only be
// published on a tick, every frame gap was quantised to that. The paced 33 ms grid then had no
// tick to land on and split between 26 and 52 ms, which is the 24-31 / 40-55 bucket pair the
// gap histogram showed.
//
// Not sleeping costs nothing in throughput: if the queue is empty there is by definition no
// engine work to do, and the next tick is 16 ms away. The budget is kept as a CEILING so a
// pathological event storm still cannot hold the tick indefinitely.
//
// stopAtPluginFrame (T-576, 2026-11-23): with the plugin lane open every frame of the player's is a frame for the
// card, and the lane copies the player's newest. A pump that went on after taking one took the next as well before
// anything was painted, and the first was never shown: 3 of Age of War's 33 frames a second with nothing touched, 5
// to 11 under taps and clicks, every one of them this (the count's "lost late": docs/rounds/t576-count-2026-11-22).
// So the pump returns at the event that brought a frame; the tick paints it and the next tick goes on.
int PumpReadyMainThread(int msBudget, bool stopAtPluginFrame) {
  nsCOMPtr<nsIThread> thread;
  NS_GetCurrentThread(getter_AddRefs(thread));
  struct timespec ts0; clock_gettime(CLOCK_MONOTONIC, &ts0);
  int ran = 0;
  const bool watch = stopAtPluginFrame && jihad_plugin_frame_seq;
  const uint32_t seq0 = watch ? jihad_plugin_frame_seq() : 0;
  for (;;) {
    JihadStallEventBegin();
    bool ran1 = NS_ProcessNextEvent(thread, false);
    JihadStallEventEnd();
    if (!ran1) break;   // nothing ready: do not wait for more
    ++ran;
    if (watch && jihad_plugin_frame_seq() != seq0) break;
    JIHAD_GTK_PUMP();
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    long ms = (ts.tv_sec - ts0.tv_sec) * 1000 + (ts.tv_nsec - ts0.tv_nsec) / 1000000;
    if (ms >= msBudget) break;
  }
  return ran;
}

void GoannaRenderPage::PumpReady(int msBudget, bool stopAtPluginFrame) { PumpReadyMainThread(msBudget, stopAtPluginFrame); }

bool GoannaRenderPage::TakeThemeEvent(std::string* kind, std::string* json, std::string* origin, std::string* base) {
  if (!mChrome || mChrome->mThemeKind.empty()) return false;
  if (kind) *kind = mChrome->mThemeKind;
  if (json) *json = mChrome->mThemeJson;
  if (origin) *origin = mChrome->mThemeOrigin;
  if (base) *base = mChrome->mThemeBase;
  mChrome->mThemeKind.clear(); mChrome->mThemeJson.clear(); mChrome->mThemeOrigin.clear(); mChrome->mThemeBase.clear();
  return true;
}

bool GoannaRenderPage::TakeTitleChanged() {
  if (!mChrome || !mChrome->mTitleChanged) return false;
  mChrome->mTitleChanged = false;
  return true;
}

void GoannaRenderPage::PumpFor(int msBudget) {
  nsCOMPtr<nsIThread> thread;
  NS_GetCurrentThread(getter_AddRefs(thread));
  struct timespec ts0; clock_gettime(CLOCK_MONOTONIC, &ts0);
  for (;;) {
    JihadStallEventBegin();
    NS_ProcessNextEvent(thread, false);
    JihadStallEventEnd();
    JIHAD_GTK_PUMP();
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    long ms = (ts.tv_sec - ts0.tv_sec) * 1000 + (ts.tv_nsec - ts0.tv_nsec) / 1000000;
    if (ms >= msBudget) break;
    g_usleep(1000);
  }
}

bool GoannaRenderPage::LoadUrlAndWait(const char* url, int timeoutSec) {
  if (!LoadUrl(url)) return false;
  nsCOMPtr<nsIThread> thread;
  NS_GetCurrentThread(getter_AddRefs(thread));
  time_t start = time(nullptr);
  while (!mChrome->mDone && (time(nullptr) - start) < timeoutSec) {
    JihadStallEventBegin();
    NS_ProcessNextEvent(thread, false);
    JihadStallEventEnd();
    JIHAD_GTK_PUMP();
    g_usleep(1000);
  }
  return mChrome->mDone;
}

bool GoannaRenderPage::SetHtml(const char* body) {
  if (!body) return false;
  std::string url = "data:text/html;charset=utf-8,";
  url += body;
  return LoadUrl(url.c_str());
}
bool GoannaRenderPage::CanGoBack() {
  if (!mChrome) return false;
  nsCOMPtr<nsIWebNavigation> n = do_QueryInterface(mChrome->mBrowser);
  bool v = false; if (n) n->GetCanGoBack(&v); return v;
}
bool GoannaRenderPage::CanGoForward() {
  if (!mChrome) return false;
  nsCOMPtr<nsIWebNavigation> n = do_QueryInterface(mChrome->mBrowser);
  bool v = false; if (n) n->GetCanGoForward(&v); return v;
}

void GoannaRenderPage::GoBack()    { if (mChrome) { BeginLoad(); nsCOMPtr<nsIWebNavigation> n = do_QueryInterface(mChrome->mBrowser); if (n) n->GoBack(); } }
void GoannaRenderPage::GoForward() { if (mChrome) { BeginLoad(); nsCOMPtr<nsIWebNavigation> n = do_QueryInterface(mChrome->mBrowser); if (n) n->GoForward(); } }
void GoannaRenderPage::Reload()    { if (mChrome) { BeginLoad(); nsCOMPtr<nsIWebNavigation> n = do_QueryInterface(mChrome->mBrowser); if (n) n->Reload(nsIWebNavigation::LOAD_FLAGS_NONE); } }
void GoannaRenderPage::Stop()      { if (mChrome) { nsCOMPtr<nsIWebNavigation> n = do_QueryInterface(mChrome->mBrowser); if (n) n->Stop(nsIWebNavigation::STOP_ALL); } }

void GoannaRenderPage::ClearHistory() {
  if (!mChrome) return;
  nsCOMPtr<nsIWebNavigation> nav = do_QueryInterface(mChrome->mBrowser);
  if (!nav) return;
  nsCOMPtr<nsISHistory> sh;
  nav->GetSessionHistory(getter_AddRefs(sh));
  if (!sh) return;
  int32_t count = 0;
  sh->GetCount(&count);
  if (count > 0) sh->PurgeHistory(count);
}

bool GoannaRenderPage::LoadDone() const { return mChrome && mChrome->mDone; }

int GoannaRenderPage::GetLoadProgress() const { return mChrome ? mChrome->mProgressPct : 0; }

bool GoannaRenderPage::TakeDirtyRect(int* x, int* y, int* w, int* h) {
  if (!mOffscreen || !mWidget || !jihad_offscreen_take_dirty_rect) return false;
  int32_t rx = 0, ry = 0, rw = 0, rh = 0;
  if (!jihad_offscreen_take_dirty_rect(mWidget, &rx, &ry, &rw, &rh)) return false;
  if (rw <= 0 || rh <= 0) return false;
  if (x) *x = rx; if (y) *y = ry; if (w) *w = rw; if (h) *h = rh;
  return true;
}

bool GoannaRenderPage::TakeDirty() {
  if (!mOffscreen || !mWidget || !jihad_offscreen_take_dirty) return false;
  return jihad_offscreen_take_dirty(mWidget);
}

// How many plugin frames have arrived in this process, ever. 0 when the running libxul does not
// export the symbol, which is also the "no plugin has drawn" value, so a caller only ever needs
// to compare it against what it saw last.
uint32_t GoannaRenderPage::PluginFrameSeq() {
  if (!jihad_plugin_frame_seq) return 0;
  return jihad_plugin_frame_seq();
}

// Ask the plugin for the next frame. Returns how many instances were asked; 0 both when no
// plugin is running and when the engine cannot pull, and the caller wants the same thing in
// either case — leave the plugin's own clock alone.
int GoannaRenderPage::RequestPluginFrame() {
  if (!jihad_plugin_request_frame) return 0;
  return jihad_plugin_request_frame();
}

// The page's movies told they have the focus (or lost it): how many were told. See the engine's
// jihad_plugin_palm_page_focus for why a card come in front must say so.
int GoannaRenderPage::PluginPageFocus(bool gain) {
  if (!jihad_plugin_palm_page_focus || !mChrome || !mChrome->mBrowser) return 0;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  return ds ? jihad_plugin_palm_page_focus(ds, gain ? 1 : 0) : 0;
}

void GoannaRenderPage::AdoptContentLoad() {
  if (!mChrome) return;
  // OnStateChange already reset the per-load state (mDone/failure/progress) at this nav's STATE_START,
  // so mDone accurately reflects whether the POST is still loading or already finished — do NOT touch
  // it here (resetting a finished load to not-done would stall it to the watchdog — Codex F-332).
  mChrome->mFocusedEditable = nullptr;   // the submitted form's field belongs to the old document
  // If the nav is STILL in flight, mark it programmatic so its own redirect/subframe STARTs aren't
  // re-detected as fresh link clicks. If it already COMPLETED (a fast POST whose STATE_STOP already
  // reset mProgrammaticLoad to false), leave it false so the NEXT content nav is still detected.
  if (!mChrome->mDone) mChrome->mProgrammaticLoad = true;
}

// Reset mProgrammaticLoad so a content nav on a watchdog-dismissed partial page is still detected
// (Codex F-333). Used by the stall watchdog, which — unlike a command load — must not leave the
// engine looking "mid command load" once the overlay is gone.
void GoannaRenderPage::ClearProgrammaticLoad() {
  if (mChrome) mChrome->mProgrammaticLoad = false;
}

bool GoannaRenderPage::TakeEndedInHandoff() {
  if (!mChrome || !mChrome->mEndedInHandoff) return false;
  mChrome->mEndedInHandoff = false;
  return true;
}

bool GoannaRenderPage::DidRedirect() const { return mChrome && mChrome->mRedirected; }

bool GoannaRenderPage::TakeLinkClicked(std::string* url, bool* isPost, std::string* referrer, uint32_t* policy) {
  if (!mChrome || !mChrome->mLinkClicked) return false;
  if (url) *url = std::string(mChrome->mLinkUrl.get());
  if (isPost) *isPost = mChrome->mLinkIsPost;
  if (referrer) *referrer = std::string(mChrome->mLinkReferrer.get());
  if (policy) *policy = mChrome->mLinkReferrerPolicy;
  mChrome->mNextTrigger = mChrome->mLinkTrigger;
  mChrome->mNextIsHistory = mChrome->mLinkIsHistory;
  mChrome->mLinkClicked = false;   // consume
  mChrome->mLinkUrl.Truncate();
  return true;
}

bool GoannaRenderPage::GetCertError(std::string* host, int* code) {
  if (!mChrome || !mChrome->mCertError) return false;
  if (host) *host = std::string(mChrome->mCertHost.get());
  if (code) *code = (int)(uint32_t)mChrome->mErrorStatus;
  return true;
}

bool GoannaRenderPage::GetCertProblem(jihad::certstore::Problem* out) {
  if (!out || !mChrome || !mChrome->mCertError) return false;
  out->haveFlags = mChrome->mCertFlagsValid;
  out->untrusted = mChrome->mCertUntrusted;
  out->domainMismatch = mChrome->mCertDomainMismatch;
  out->notValidNow = mChrome->mCertTimeInvalid;
  out->expired = false;
  out->selfSigned = false;
  if (!mChrome->mCertCert) return true;
  bool selfSigned = false;
  if (NS_SUCCEEDED(mChrome->mCertCert->GetIsSelfSigned(&selfSigned)))
    out->selfSigned = selfSigned;
  // nsISSLStatus only says "not valid at this time"; the card can say EXPIRED,
  // which is the more useful sentence, so ask the certificate which side of its
  // window we are on.
  if (out->notValidNow) {
    nsCOMPtr<nsIX509CertValidity> validity;
    mChrome->mCertCert->GetValidity(getter_AddRefs(validity));
    PRTime notAfter = 0;
    if (validity && NS_SUCCEEDED(validity->GetNotAfter(&notAfter)) && notAfter) {
      const PRTime nowUs = (PRTime)time(nullptr) * (PRTime)1000000;
      out->expired = (nowUs > notAfter);
    }
  }
  return true;
}

static void jihadJsonField(std::string& out, const char* key, const nsAString& value, bool* first) {
  NS_ConvertUTF16toUTF8 v(value);
  if (v.IsEmpty()) return;
  if (!*first) out += ',';
  *first = false;
  out += '"'; out += key; out += "\":\"";
  for (const char* p = v.get(); *p; ++p) {
    unsigned char c = (unsigned char)*p;
    if (c == '"' || c == '\\') { out += '\\'; out += (char)c; }
    else if (c < 0x20 || c == 0x7f) { char b[8]; snprintf(b, sizeof b, "\\u%04x", c); out += b; }
    // U+2028 / U+2029 (E2 80 A8 / A9) end a line in JavaScript; this JSON is also loaded as a
    // script, and '<' is escaped so the value can never look like markup to anything.
    else if (c == 0xE2 && (unsigned char)p[1] == 0x80 && ((unsigned char)p[2] == 0xA8 || (unsigned char)p[2] == 0xA9)) {
      out += ((unsigned char)p[2] == 0xA8) ? "\\u2028" : "\\u2029"; p += 2;
    }
    else if (c == '<') out += "\\u003c";
    else out += (char)c;
  }
  out += '"';
}

bool GoannaRenderPage::NotifyChrome(const char* topic, const char* data) {
  if (!mChrome || !mChrome->mBrowser || !topic) return false;
  nsCOMPtr<mozIDOMWindowProxy> win;
  mChrome->mBrowser->GetContentDOMWindow(getter_AddRefs(win));
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  if (!win || !obs) return false;
  return NS_SUCCEEDED(obs->NotifyObservers(win, topic, NS_ConvertUTF8toUTF16(data ? data : "").get()));
}

// Find's step from a match in a text field, asked of jihadPageCommands.js (findStepInField; mode 'f' Next, 'b' Prev,
// 'n' another word): 1 the field had a match that way and it is selected, 2 the document's selection stands just past
// the field, 0 no match is in a field.
int GoannaRenderPage::FindStepInField(const char* text, char mode) {
  if (!mChrome || !mChrome->mBrowser || !text) return 0;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  nsCOMPtr<nsISupportsString> q = do_CreateInstance("@mozilla.org/supports-string;1");
  if (!u || !obs || !q) return 0;
  uint64_t id = 0;
  if (NS_FAILED(u->GetOuterWindowID(&id))) return 0;
  char b[40];
  snprintf(b, sizeof b, "%c %llu ", mode, (unsigned long long)id);
  nsAutoString d; d.AssignASCII(b); d.Append(NS_ConvertUTF8toUTF16(text));
  q->SetData(d);
  obs->NotifyObservers(q, "jihad-find-step", nullptr);
  nsAutoString a; q->GetData(a);
  return a.EqualsLiteral("1") ? 1 : a.EqualsLiteral("2") ? 2 : 0;
}

// See the header. The question goes to the logins component as an observer notification whose subject is a string it
// answers in place ("probe|tap <the page's outer window id> <x> <y>" in, "0|1|2" out); the point is in the top
// window's client pixels, as ClickAt has it. No value passes here in either direction.
int GoannaRenderPage::FormFillTap(int x, int y, bool act) {
  if (!mChrome || !mChrome->mBrowser) return 0;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  nsCOMPtr<nsISupportsString> q = do_CreateInstance("@mozilla.org/supports-string;1");
  if (!u || !obs || !q) return 0;
  uint64_t id = 0;
  if (NS_FAILED(u->GetOuterWindowID(&id))) return 0;
  char b[96];
  snprintf(b, sizeof b, "%s %llu %d %d", act ? "tap" : "probe", (unsigned long long)id, x, y);
  q->SetData(NS_ConvertASCIItoUTF16(b));
  obs->NotifyObservers(q, "jihad-formfill-tap", nullptr);
  nsAutoString a; q->GetData(a);
  return a.EqualsLiteral("2") ? 2 : a.EqualsLiteral("1") ? 1 : 0;
}

uint64_t GoannaRenderPage::TopOuterWindowId() {
  if (!mChrome || !mChrome->mBrowser) return 0;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  uint64_t id = 0;
  if (!u || NS_FAILED(u->GetOuterWindowID(&id))) return 0;
  return id;
}

// Notification with no page behind it (printer discovery).
bool NotifyChromeGlobal(const char* topic, const char* data) {
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  if (!obs || !topic) return false;
  return NS_SUCCEEDED(obs->NotifyObservers(nullptr, topic, NS_ConvertUTF8toUTF16(data ? data : "").get()));
}

// A certificate as the fields a card shows — the shape com.palm.certificatemanager answers
// with (subject / issuer / dates / serial), which is what both shells' certificate views
// were written against. `extra`, when not empty, is further top-level members.
static bool jihadCertJson(nsIX509Cert* c, const std::string& extra, std::string* json) {
  if (!c || !json) return false;
  nsAutoString s;
  std::string subject, issuer, top;
  bool f = true;
  s.Truncate(); c->GetCommonName(s);         jihadJsonField(subject, "commonname", s, &f);
  s.Truncate(); c->GetOrganization(s);       jihadJsonField(subject, "organization", s, &f);
  s.Truncate(); c->GetOrganizationalUnit(s); jihadJsonField(subject, "unit", s, &f);
  f = true;
  s.Truncate(); c->GetIssuerCommonName(s);       jihadJsonField(issuer, "commonname", s, &f);
  s.Truncate(); c->GetIssuerOrganization(s);     jihadJsonField(issuer, "organization", s, &f);
  s.Truncate(); c->GetIssuerOrganizationUnit(s); jihadJsonField(issuer, "unit", s, &f);
  f = true;
  nsCOMPtr<nsIX509CertValidity> validity;
  c->GetValidity(getter_AddRefs(validity));
  if (validity) {
    s.Truncate(); validity->GetNotBeforeLocalTime(s); jihadJsonField(top, "startdate", s, &f);
    s.Truncate(); validity->GetNotAfterLocalTime(s);  jihadJsonField(top, "expiredate", s, &f);
  }
  s.Truncate(); c->GetSerialNumber(s);      jihadJsonField(top, "serialNumber", s, &f);
  s.Truncate(); c->GetSha256Fingerprint(s); jihadJsonField(top, "sha256", s, &f);
  *json = "{\"returnValue\":true,\"subject\":{" + subject + "},\"issuer\":{" + issuer + "}";
  if (!top.empty()) { *json += ","; *json += top; }
  if (!extra.empty()) { *json += ","; *json += extra; }
  *json += "}";
  return true;
}

bool GoannaRenderPage::GetCertInfoJson(std::string* json) {
  if (!json || !mChrome || !mChrome->mCertCert) return false;
  return jihadCertJson(mChrome->mCertCert, std::string(), json);
}

// The certificate of the page that is LOADED (the padlock in the address bar), as opposed
// to the one a failed load is asking about (above). It comes from the docshell's security
// UI, which follows the document through back/forward and bfcache; the connection's
// protocol and cipher ride along, and whether the page pulled in anything insecure.
bool GoannaRenderPage::GetPageCertInfoJson(std::string* json) {
  if (!json || !mChrome || !mChrome->mBrowser) return false;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return false;
  nsCOMPtr<nsISecureBrowserUI> ui;
  ds->GetSecurityUI(getter_AddRefs(ui));
  nsCOMPtr<nsISSLStatusProvider> prov = do_QueryInterface(ui);
  nsCOMPtr<nsISSLStatus> st;
  if (prov) prov->GetSSLStatus(getter_AddRefs(st));
  nsCOMPtr<nsIX509Cert> cert;
  if (st) st->GetServerCert(getter_AddRefs(cert));
  if (!cert) return false;
  uint32_t state = 0;
  ui->GetState(&state);
  nsAutoCString cipher; st->GetCipherName(cipher);
  uint32_t bits = 0; st->GetSecretKeyLength(&bits);
  // Unknown stays unknown: 0 is SSL_VERSION_3, and the call fails when the status was
  // restored without its cipher suite (a cache hit).
  int32_t ver = -1;
  { uint16_t v = 0; if (NS_SUCCEEDED(st->GetProtocolVersion(&v))) ver = v; }
  const char* proto = ver == nsISSLStatus::TLS_VERSION_1_3 ? "TLS 1.3"
                    : ver == nsISSLStatus::TLS_VERSION_1_2 ? "TLS 1.2"
                    : ver == nsISSLStatus::TLS_VERSION_1_1 ? "TLS 1.1"
                    : ver == nsISSLStatus::TLS_VERSION_1   ? "TLS 1.0"
                    : ver == nsISSLStatus::SSL_VERSION_3   ? "SSL 3" : "";
  std::string extra = "\"secure\":true";
  // What a certificate SAYS is half of it; whether it was believed is the other half.
  //   broken      the engine does not count the page as secure although it came over TLS:
  //               it loaded something that did not, or the connection itself is weak
  //               (STATE_IS_BROKEN covers both and does not say which);
  //   overridden  the certificate did not verify and the user chose to accept it — it gets
  //               a padlock like any other, and this is the only thing that tells them apart;
  //   untrusted / mismatch / badTime   why it did not verify.
  bool untrusted = false, mismatch = false, badTime = false;
  st->GetIsUntrusted(&untrusted);
  st->GetIsDomainMismatch(&mismatch);
  st->GetIsNotValidAtThisTime(&badTime);
  const bool overridden = (state & nsIWebProgressListener::STATE_CERT_USER_OVERRIDDEN) != 0;
  extra += (state & nsIWebProgressListener::STATE_IS_BROKEN) ? ",\"broken\":true" : ",\"broken\":false";
  extra += overridden ? ",\"overridden\":true" : ",\"overridden\":false";
  extra += untrusted ? ",\"untrusted\":true" : ",\"untrusted\":false";
  extra += mismatch ? ",\"mismatch\":true" : ",\"mismatch\":false";
  extra += badTime ? ",\"badTime\":true" : ",\"badTime\":false";
  std::string conn; bool f = true;
  jihadJsonField(conn, "protocol", NS_ConvertASCIItoUTF16(proto), &f);
  jihadJsonField(conn, "cipher", NS_ConvertUTF8toUTF16(cipher), &f);
  char kb[40]; snprintf(kb, sizeof kb, "%s\"keyLength\":%u", conn.empty() ? "" : ",", (unsigned)bits);
  extra += ",\"connection\":{" + conn + kb + "}";
  return jihadCertJson(cert, extra, json);
}

bool GoannaRenderPage::GetCertDer(std::string* der) {
  if (!mChrome || !mChrome->mCertCert) return false;
  uint32_t len = 0;
  uint8_t* data = nullptr;
  nsresult rv = mChrome->mCertCert->GetRawDER(&len, &data);
  if (NS_FAILED(rv) || !data || !len) {
    fprintf(stderr, "[jihad-bs] ssl: getRawDER rv=0x%x len=%u\n", (unsigned)rv, (unsigned)len);
    if (data) free(data);
    return false;
  }
  if (der) der->assign(reinterpret_cast<const char*>(data), (size_t)len);
  free(data);   // XPCOM out-arrays come from moz_xmalloc
  return true;
}

bool GoannaRenderPage::AcceptCurrentCert(bool aPermanent) {
  if (!mChrome || !mChrome->mCertError || !mChrome->mCertCert) {
    fprintf(stderr, "[jihad-bs] ssl: no cert to accept (chrome=%d certErr=%d cert=%d)\n",
            (int)!!mChrome, mChrome ? (int)mChrome->mCertError : -1,
            mChrome ? (int)!!mChrome->mCertCert : -1);
    return false;
  }
  nsCOMPtr<nsICertOverrideService> ovr =
    do_GetService(NS_CERTOVERRIDE_CONTRACTID);
  if (!ovr) {
    fprintf(stderr, "[jihad-bs] ssl: no cert-override service (%s)\n", NS_CERTOVERRIDE_CONTRACTID);
    return false;
  }
  uint32_t bits = nsICertOverrideService::ERROR_UNTRUSTED |
                  nsICertOverrideService::ERROR_MISMATCH |
                  nsICertOverrideService::ERROR_TIME;
  // temporary = !permanent. This used to be hardcoded true, so "Trust Always"
  // and "Trust Once" were the same thing and the always-arm died with the
  // daemon: nsICertOverrideService only writes cert_override.txt in the profile
  // for a NON-temporary override.
  nsresult rv = ovr->RememberValidityOverride(mChrome->mCertHost, mChrome->mCertPort,
                                              mChrome->mCertCert, bits,
                                              /*temporary*/!aPermanent);
  fprintf(stderr, "[jihad-bs] ssl: RememberValidityOverride(%s:%d, %s) rv=0x%x\n",
          mChrome->mCertHost.get(), mChrome->mCertPort,
          aPermanent ? "permanent" : "session", (unsigned)rv);
  return NS_SUCCEEDED(rv);
}

// T-601 (cavekit-gre-widgets.md R1, from the Atlas app's media session): a Bluetooth headset's media key, from the
// card by the daemon's own service, on the page's <video> and <audio>: the one playing (pause, playpause, stop,
// next, prev act on it), else the one that played last or the first with a source (play, playpause start it);
// next and prev move 10 s where a page has no playlist. Chrome's own media (the controls' sounds) is not here.
bool GoannaRenderPage::MediaKey(const std::string& key) {
  if (!mChrome) return false;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return false;
  nsCOMPtr<nsIContentViewer> cv; ds->GetContentViewer(getter_AddRefs(cv));
  if (!cv) return false;
  nsCOMPtr<nsIDOMDocument> doc; cv->GetDOMDocument(getter_AddRefs(doc));
  if (!doc) return false;
  nsCOMPtr<nsIDOMNodeList> list;
  if (NS_FAILED(doc->QuerySelectorAll(NS_LITERAL_STRING("video, audio"), getter_AddRefs(list))) || !list) return false;
  uint32_t n = 0; list->GetLength(&n);
  nsCOMPtr<nsIDOMHTMLMediaElement> playing, played, first;   // played: paused with a position, the one that played last
  for (uint32_t i = 0; i < n; i++) {
    nsCOMPtr<nsIDOMNode> node; list->Item(i, getter_AddRefs(node));
    nsCOMPtr<nsIDOMHTMLMediaElement> m = do_QueryInterface(node);
    if (!m) continue;
    if (!first) first = m;
    bool paused = true; m->GetPaused(&paused);
    double t = 0; m->GetCurrentTime(&t);
    if (!paused) { if (!playing) playing = m; }
    else if (t > 0 && !played) { played = m; }
  }
  nsCOMPtr<nsIDOMHTMLMediaElement> m = playing ? playing : (played ? played : first);
  if (!m) return false;
  bool paused = true; m->GetPaused(&paused);
  double t = 0; m->GetCurrentTime(&t);
  nsresult rv = NS_OK;
  if (key == "play") { if (paused) rv = m->Play(); }
  else if (key == "pause") { if (!paused) rv = m->Pause(); }
  else if (key == "playpause" || key == "play_pause" || key == "toggle") { rv = paused ? m->Play() : m->Pause(); }
  else if (key == "stop") { if (!paused) rv = m->Pause(); if (NS_SUCCEEDED(rv)) rv = m->SetCurrentTime(0); }
  else if (key == "next" || key == "forward") { rv = m->SetCurrentTime(t + 10); }
  else if (key == "prev" || key == "previous" || key == "rewind") { rv = m->SetCurrentTime(std::max(0.0, t - 10)); }
  else { return false; }
  fprintf(stderr, "[jihad-bs] media key %s -> %s (%u elements, %s)\n", key.c_str(), NS_SUCCEEDED(rv) ? "ok" : "failed", n,
          playing ? "the playing one" : played ? "the one that played last" : "the first");
  return NS_SUCCEEDED(rv);
}

bool GoannaRenderPage::VideoPlaying() {
  if (!mChrome) return false;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return false;
  nsCOMPtr<nsIContentViewer> cv; ds->GetContentViewer(getter_AddRefs(cv));
  if (!cv) return false;
  nsCOMPtr<nsIDOMDocument> doc; cv->GetDOMDocument(getter_AddRefs(doc));
  if (!doc) return false;
  nsCOMPtr<nsIDOMNodeList> list;
  if (NS_FAILED(doc->QuerySelectorAll(NS_LITERAL_STRING("video"), getter_AddRefs(list))) || !list) return false;
  uint32_t n = 0; list->GetLength(&n);
  for (uint32_t i = 0; i < n; i++) {
    nsCOMPtr<nsIDOMNode> node; list->Item(i, getter_AddRefs(node));
    nsCOMPtr<nsIDOMHTMLMediaElement> m = do_QueryInterface(node);
    if (!m) continue;
    bool paused = true, ended = false; m->GetPaused(&paused); m->GetEnded(&ended);
    if (!paused && !ended) return true;
  }
  return false;
}

// T-697: as VideoPlaying, in the page's frames too (an embedded player, YouTube's in an iframe): every docshell of the
// page, each document's <video> elements. The overlap's gate (BrowserPageGoanna), read once a second. VideoPlaying stays
// the top document's (T-602's screen-lock notice is what it was)
bool GoannaRenderPage::VideoPlayingInFrames() {
  if (!mChrome) return false;
  nsCOMPtr<nsIDocShell> rootDs = GetDocShell(mChrome->mBrowser);
  if (!rootDs) return false;
  nsCOMPtr<nsISimpleEnumerator> en;
  rootDs->GetDocShellEnumerator(nsIDocShellTreeItem::typeAll, nsIDocShell::ENUMERATE_FORWARDS, getter_AddRefs(en));
  bool more = false;
  while (en && NS_SUCCEEDED(en->HasMoreElements(&more)) && more) {
    nsCOMPtr<nsISupports> item;
    if (NS_FAILED(en->GetNext(getter_AddRefs(item)))) break;
    nsCOMPtr<nsIDocShell> ds = do_QueryInterface(item);
    if (!ds) continue;
    nsCOMPtr<nsIContentViewer> cv; ds->GetContentViewer(getter_AddRefs(cv));
    if (!cv) continue;
    nsCOMPtr<nsIDOMDocument> doc; cv->GetDOMDocument(getter_AddRefs(doc));
    if (!doc) continue;
    nsCOMPtr<nsIDOMNodeList> list;
    if (NS_FAILED(doc->QuerySelectorAll(NS_LITERAL_STRING("video"), getter_AddRefs(list))) || !list) continue;
    uint32_t n = 0; list->GetLength(&n);
    for (uint32_t i = 0; i < n; i++) {
      nsCOMPtr<nsIDOMNode> node; list->Item(i, getter_AddRefs(node));
      nsCOMPtr<nsIDOMHTMLMediaElement> m = do_QueryInterface(node);
      if (!m) continue;
      bool paused = true, ended = false; m->GetPaused(&paused); m->GetEnded(&ended);
      if (!paused && !ended) return true;
    }
  }
  return false;
}

// T-695: the engine (patch 0149) lets a page's element go full screen inside this embedding's window: it fills the
// view, and the card is told (BrowserPageGoanna's tick, "page-fullscreen") to hide its own bars.
bool GoannaRenderPage::InDomFullscreen() {
  if (!mChrome) return false;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return false;
  nsCOMPtr<nsIContentViewer> cv; ds->GetContentViewer(getter_AddRefs(cv));
  if (!cv) return false;
  nsIDocument* doc = cv->GetDocument();
  return doc && doc->GetUnretargetedFullScreenElement() != nullptr;
}
void GoannaRenderPage::ExitDomFullscreen() {
  if (!mChrome || !mChrome->mBrowser) return;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (u) u->ExitFullscreen();
}

bool GoannaRenderPage::GetLoadError(bool* failed, int* code, std::string* url) {
  if (!mChrome) return false;
  if (failed) *failed = mChrome->mLoadFailed;
  if (code) *code = (int)(uint32_t)mChrome->mErrorStatus;
  if (url) *url = mChrome->mFailedUrl.IsEmpty()
             ? CurrentUri() : std::string(mChrome->mFailedUrl.get());
  return true;
}

std::string GoannaRenderPage::CurrentUri() {
  if (!mChrome) return std::string();
  nsCOMPtr<nsIWebNavigation> nav = do_QueryInterface(mChrome->mBrowser);
  if (!nav) return std::string();
  nsCOMPtr<nsIURI> uri; nav->GetCurrentURI(getter_AddRefs(uri));
  if (!uri) return std::string();
  nsCString spec; uri->GetSpec(spec);
  return std::string(spec.get());
}

std::string GoannaRenderPage::GetTitle() {
  if (!mChrome) return std::string();
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return std::string();
  nsCOMPtr<nsIContentViewer> cv;
  ds->GetContentViewer(getter_AddRefs(cv));
  if (!cv) return std::string();
  nsCOMPtr<nsIDOMDocument> doc;
  cv->GetDOMDocument(getter_AddRefs(doc));
  if (!doc) return std::string();
  nsAutoString title; doc->GetTitle(title);
  return std::string(NS_ConvertUTF16toUTF8(title).get());
}

// DIAGNOSTIC (gated on a URL marker): programmatically focus the first <input> and dispatch real
// key events into the engine, to verify — WITHOUT a physical VKB tap — that (a) focusing an editable
// no longer crashes headless and (b) SendKeyEvent no longer null-derefs mTabChild (UXP patch 0010).
// Logs each step so the last line before any daemon respawn pinpoints a remaining crash site.


// --- process-global browser services ---------------------------------------
void SetUserAgentOverride(const char* ua) {
  // Only apply a NON-empty UA. The isis adapter/UI sends an empty setUserAgent at
  // connect; without this guard it would wipe the complete default UA set at engine
  // init (EngineHost) and the engine would fall back to the branding-stripped
  // "Goanna/ /x.y" string (empty app-name/version fields).
  if (!ua || !*ua) return;
  nsCOMPtr<nsIPrefBranch> pb = do_GetService("@mozilla.org/preferences-service;1");
  if (pb) pb->SetCharPref("general.useragent.override", ua);
}
// The two destructive privacy actions. Both are reached from TWO callers — the frozen YAP
// commands (asyncCmdClearCache/asyncCmdClearCookies) and this variant's Luna service — so the
// acknowledgement is raised HERE rather than in either caller, and neither route can be the
// silent one.
//
// They were silent before (cavekit-gre-widgets.md R5): a user tapped "Clear cookies" in
// Preferences and nothing whatsoever changed on screen, because the only way the daemon could
// say anything was a msgDialog* that blocks the whole render loop until the card answers. A
// confirmation of something the user just asked for is the archetypal message that does not
// deserve a modal, so it takes the non-blocking channel. See DialogService.h.
void ClearCache() {
  nsCOMPtr<nsICacheStorageService> c =
    do_GetService("@mozilla.org/netwerk/cache-storage-service;1");
  if (c) c->Clear();
  PostNotification("privacy", "Cache cleared.");
}
void ClearCookies() {
  nsCOMPtr<nsICookieManager> cm = do_GetService("@mozilla.org/cookiemanager;1");
  if (cm) cm->RemoveAll();
  PostNotification("privacy", "Cookies cleared.");
}
// See GoannaRenderPage.h. nsIPrefBranch::GetCharPref hands back a malloc'd buffer that the
// caller owns, so it is freed here on both paths.
bool GetChromeSettings(std::string* outJson) {
  if (!outJson) return false;
  nsCOMPtr<nsIPrefBranch> pb = do_GetService("@mozilla.org/preferences-service;1");
  if (!pb) return false;
  // Raw char** rather than nsXPIDLCString: GetCharPref hands back a moz_xmalloc'd buffer the
  // caller owns, and freeing it here keeps this file's include set untouched.
  char* val = nullptr;
  if (NS_FAILED(pb->GetCharPref("jihad.chrome.settings", &val)) || !val) return false;
  bool ok = (*val != '\0');
  if (ok) outJson->assign(val);
  free(val);
  return ok;
}
bool GetThemeJson(std::string* outJson) {
  if (!outJson) return false;
  nsCOMPtr<nsIPrefBranch> pb = do_GetService("@mozilla.org/preferences-service;1");
  if (!pb) return false;
  char* val = nullptr;
  if (NS_FAILED(pb->GetCharPref("jihad.theme.current", &val)) || !val) return false;
  bool ok = (*val != '\0');
  if (ok) outJson->assign(val);
  free(val);
  return ok;
}
// ── PNG out of a frame (bookmark thumbnails) ─────────────────────────────────────────────────
bool WritePngBgra(const char* path, const unsigned char* bgra, int w, int h, int stride) {
  if (!path || !*path || !bgra || w <= 0 || h <= 0 || stride < w * 4) return false;
  nsCOMPtr<imgIEncoder> enc = do_CreateInstance("@mozilla.org/image/encoder;2?type=image/png");
  if (!enc) return false;
  // HOSTARGB is a 32-bit 0xAARRGGBB word in host order, which on this little-endian target is
  // exactly the B,G,R,A byte order of the offscreen buffer.
  nsresult rv = enc->InitFromData(bgra, (uint32_t)stride * (uint32_t)h, (uint32_t)w, (uint32_t)h,
                                  (uint32_t)stride, imgIEncoder::INPUT_FORMAT_HOSTARGB, EmptyString());
  if (NS_FAILED(rv)) return false;
  nsCOMPtr<nsIInputStream> in = do_QueryInterface(enc);
  if (!in) return false;
  FILE* f = fopen(path, "wb");
  if (!f) return false;
  bool ok = true;
  char buf[8192];
  for (;;) {
    uint32_t n = 0;
    rv = in->Read(buf, sizeof buf, &n);
    if (NS_FAILED(rv)) { ok = false; break; }
    if (n == 0) break;
    if (fwrite(buf, 1, n, f) != n) { ok = false; break; }
  }
  fclose(f);
  if (ok) chmod(path, 0644); else unlink(path);
  return ok;
}

// ── Flash on/off (cavekit-addons-extensions.md R7, owner decision 2026-10-02) ───────────────
void GetFlashState(bool* available, bool* enabled) {
  if (available) {
    *available = false;
    const std::string dirs[] = { jihad::RuntimeProfileDir() + "/plugins", std::string(kSystemPluginDir) };
    for (const std::string& d : dirs) {
      if (access((d + "/libflashplayer.so").c_str(), R_OK) == 0) { *available = true; break; }
    }
  }
  if (enabled) {
    *enabled = true;
    nsCOMPtr<nsIPrefBranch> pb = do_GetService("@mozilla.org/preferences-service;1");
    int32_t state = 2;
    if (pb && NS_FAILED(pb->GetIntPref("plugin.state.flash", &state))) {
      state = 2;
      pb->GetIntPref("plugin.default.state", &state);
    }
    // Only "always" plays: "ask to activate" (1), which about:addons offers, has nothing in this
    // browser to activate the plugin afterwards, so Flash does not play and is not reported as on
    // (inspector 2026-10-12).
    *enabled = (state == 2);
  }
}

void SetFlashEnabled(bool enabled) {
  nsCOMPtr<nsIPrefBranch> pb = do_GetService("@mozilla.org/preferences-service;1");
  if (!pb) return;
  // The USER branch, i.e. the same value the settings page's row writes: one stored value with
  // two places to change it, never a default that the other place silently overrides.
  pb->SetIntPref("plugin.state.flash", enabled ? 2 : 0);
  fprintf(stderr, "[jihad-bs] flash: %s (plugin.state.flash=%d)\n", enabled ? "ON" : "OFF", enabled ? 2 : 0);
}

// ── cavekit-preferences-ui.md R2/R5 (T-143) — WHO OWNS A PREF THE CARD AND THE PAGE BOTH SET ─
//
// These three prefs have TWO writers: the card, over the frozen YAP settings commands that
// land here, and about:preferences, which writes them as ordinary user prefs. Both used to
// write the USER branch, so the card always won — it sends AFTER the daemon has read prefs.js
// — and every page-side edit was overwritten on the next card launch and persisted over.
//
// DECIDED 2026-08-10: the PAGE owns the value, the CARD supplies the DEFAULT. That way round
// because what the card sends is not a user choice at all — established from source, not
// assumed, and the kit's own note had it in the wrong file:
//   * The unconditional re-applier is the ENYO FRAMEWORK, not our app. BasicWebView.initView()
//     calls blockPopupsChanged/acceptCookiesChanged/minFontSizeChanged on EVERY adapter
//     connect, from its own published defaults (blockPopups true, acceptCookies true) — PDK
//     copy under build/webos-oe/pdk/.../enyo/1.0/framework/source/palm/controls/. No app-side
//     edit can reach it, so BrowserApp.js's db8 replay is only the SECOND of two writers.
//   * minFontSize never passes through the card's preference machinery at all: no db8 copy, no
//     applyPreference entry. Its only source is the literal `minFontSize: 2` in Browser.js.
//     A hardcoded constant is exactly what a default is for.
// A user value always shadows a default and defaults are never serialised, so an
// about:preferences edit now survives the next card launch and prefs.js carries only it.
//
// The frozen contract is untouched (cavekit-ipc-contract.md R1): same commands, same wire, and
// on a profile with no user pref the effective value is identical to before this change.
// KNOWN CORNER, recorded rather than hidden: once the user HAS set one of these from
// about:preferences, the card panel's own toggle for it stops having a visible effect. That is
// the price of one authoritative writer.
// DEVICE-VERIFIED 2026-10-01 (webOS CE 3.1.0, all three variants): a checkbox and a typed number
// written by about:preferences were still user prefs, and still the effective values, after a
// card relaunch that re-sent `setBlockPopups 1 / setAcceptCookies 1 / setMinFontSize 2`.
// enableJavascript joined them the same day — see GoannaRenderPage::SetJavaScriptEnabled.
static already_AddRefed<nsIPrefBranch> CardDefaultsBranch() {
  nsCOMPtr<nsIPrefBranch> pb;
  nsCOMPtr<nsIPrefService> ps = do_GetService("@mozilla.org/preferences-service;1");
  if (ps) ps->GetDefaultBranch("", getter_AddRefs(pb));
  return pb.forget();
}
void SetMinFontSize(int px) {
  nsCOMPtr<nsIPrefBranch> pb = CardDefaultsBranch();
  if (pb) pb->SetIntPref("font.minimum-size.x-western", px);
}
void SetBlockPopups(bool block) {
  // Blocks script-initiated window.open that isn't driven by a user event.
  nsCOMPtr<nsIPrefBranch> pb = CardDefaultsBranch();
  if (pb) pb->SetBoolPref("dom.disable_open_during_load", block);
}
void SetAcceptCookies(bool accept) {
  // network.cookie.cookieBehavior: 0 = accept all, 2 = reject all.
  nsCOMPtr<nsIPrefBranch> pb = CardDefaultsBranch();
  if (pb) pb->SetIntPref("network.cookie.cookieBehavior", accept ? 0 : 2);
}

// Get the real content nsIDocShell. nsWebBrowser forwards nsIWebNavigation to
// its docshell but is not itself the docshell, so QI'ing the webBrowser fails;
// reach it through the content window's interface requestor instead.
static already_AddRefed<nsIDocShell> GetDocShell(nsIWebBrowser* wb) {
  nsCOMPtr<nsIDocShell> ds;
  if (!wb) return ds.forget();
  nsCOMPtr<mozIDOMWindowProxy> win;
  wb->GetContentDOMWindow(getter_AddRefs(win));
  nsCOMPtr<nsIInterfaceRequestor> ir = do_QueryInterface(win);
  if (!ir) return ds.forget();
  nsCOMPtr<nsIWebNavigation> wn;
  ir->GetInterface(NS_GET_IID(nsIWebNavigation), getter_AddRefs(wn));
  ds = do_QueryInterface(wn);   // the window's nsIWebNavigation IS the docshell
  return ds.forget();
}

// F-1: the identity token the download service reports as a download's origin.
// The nsWebBrowser owns this docShell for its whole life, so the raw pointer is a
// stable key while the page exists — and it is only ever COMPARED (see
// GoannaRenderPage.h / jihad::DownloadOrigin), never dereferenced.
const void* GoannaRenderPage::DocShellKey() const {
  if (!mChrome) return nullptr;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  return ds.get();
}

// ── T-067 / cavekit-input-bridging R6 — WHY SYNTHESIZED INPUT DID NOTHING ──────────────────
//
// Every synthesized event was DROPPED before it reached the DOM, on the offscreen path only.
// Nothing about this was XUL-specific: XUL was simply the only content with no hand-written
// fallback propping it up. The chain, all in UXP:
//
//   1. `nsIWidget::UsePuppetWidgets()` is `XRE_IsContentProcess()`, and this daemon is a single
//      process, so it is FALSE.
//   2. `nsDocumentViewer::ShouldAttachToTopLevel()` therefore falls through to a platform branch
//      guarded by `#if defined(XP_WIN) || defined(MOZ_WIDGET_GTK)` which ALSO demands a
//      `typeChrome` docshell. The device build is `--enable-default-toolkit=cairo-headless`, so
//      MOZ_WIDGET_GTK is not even defined — and our docshell is typeContent regardless. False.
//   3. So `nsDocumentViewer::MakeWindow` takes the `CreateWidgetForParent` branch: the root view
//      gets its own CHILD PuppetWidget registered through `nsView::InitializeWindow` ->
//      `SetWidgetListener()`, the PLAIN listener — not the ATTACHED one.
//   4. `PuppetWidget::DispatchEvent` consults `GetCurrentWidgetListener()`, which returns
//      `mAttachedWidgetListener` AND NOTHING ELSE. It never falls back to `mWidgetListener` the
//      way every real widget does (`nsWindow::DispatchEvent` -> `GetListener()`, i.e.
//      `mAttachedWidgetListener ? mAttachedWidgetListener : mWidgetListener`). PuppetWidget only
//      ever runs in a content process, where step 1 is true and the view is always attached, so
//      upstream never needed the fallback.
//   => the listener is null, `DispatchEvent` returns eIgnore, the event is discarded in silence.
//      No mousedown, no mouseup, no click, no default action, no XUL command, nothing.
//
// MEASURED, not argued: on the GTK on-screen widget path a synthesized click fires the page's
// onclick; under JIHAD_OFFSCREEN — the only path the device ever runs — the same click on the
// same engine fires nothing at all, including on plain HTML. See render/goanna/test/xul_test.cpp
// phases G and H. This also CORRECTS the reading recorded in cavekit-input-bridging R1 ("a
// synthesized click fires onclick but not the default action"): offscreen, the click was never
// generated at all, which is the real reason every native control had to be hand-activated.
//
// THE FIX used here: dispatch through the `…ToWindow` entry points. `nsContentUtils::SendMouseEvent`
// with `aToWindow == true` skips `widget->DispatchEvent` entirely and calls
// `presShell->HandleEvent(rootView->GetFrame(), …)` directly, so the un-attached PuppetWidget is
// no longer in the path. This is the documented purpose of those methods ("ensure that the event
// is dispatched to this DOM window or one of its children") and it needs NO libxul rebuild — it
// works against the engine already on the device.
//
// NOT FIXED BY THIS: `sendKeyEvent` has no `…ToWindow` variant (`nsDOMWindowUtils::SendKeyEvent`
// goes straight to `widget->DispatchEvent`), so raw key synthesis still dies in PuppetWidget.
// Text entry does not depend on it — R2/R2a drive the engine editor directly — but true keyboard
// delivery into XUL needs the engine-side fallback in PuppetWidget::DispatchEvent.
//
// WHAT THIS DOES **NOT** EXPLAIN (F-4, honesty about the evidence). The dropped-event chain above
// is verified and it fixes the DROPPED-EVENT defect. It does NOT account for the 2026-07-20 device
// report "SendMouseEvent on XUL SIGSEGVs (core dumped)": a discarded event cannot dump core. So one
// of these is true and we do not yet know which — (a) that crash was misattributed and its real
// cause is still unidentified, or (b) the device path diverges from desktop somewhere this analysis
// does not reach (the device widget probe shows theme components ABSENT, and the offscreen path now
// runs strictly MORE XUL frame code than has ever run there: holdAt -> contextmenu -> the XUL
// <menupopup> open path, tree frames, column pickers — none of which the desktop taps exercise).
// Claim only what is established: the dropped-event defect is fixed and XUL input works on the
// desktop headless build; the recorded SIGSEGV remains unattributed until a device run says
// otherwise.

// Get the content window's nsIDOMWindowUtils (for input synthesis).
static already_AddRefed<nsIDOMWindowUtils> GetWindowUtils(nsIWebBrowser* wb) {
  nsCOMPtr<nsIDOMWindowUtils> utils;
  if (!wb) return utils.forget();
  nsCOMPtr<mozIDOMWindowProxy> win;
  wb->GetContentDOMWindow(getter_AddRefs(win));
  nsCOMPtr<nsIInterfaceRequestor> ir = do_QueryInterface(win);
  if (ir) ir->GetInterface(NS_GET_IID(nsIDOMWindowUtils), getter_AddRefs(utils));
  return utils.forget();
}

// Give the content window activation + focus. The offscreen PuppetWidget
// (JIHAD_OFFSCREEN_ONLY) gets NO window-manager activation, so the document is
// treated as inactive and a synthesized mousedown+mouseup does not run the click's
// default action -> links/buttons never navigate. (On desktop the GTK window
// provides this for free, which is why link_test passes there but taps did nothing
// on device.) Activate the browser, focus the content window, and mark the docShell
// active so click default-actions fire.
static void ActivateContent(nsIWebBrowser* wb) {
  if (!wb) return;
  nsCOMPtr<nsIWebBrowserFocus> focus = do_QueryInterface(wb);
  if (focus) {
    focus->Activate();
    nsCOMPtr<mozIDOMWindowProxy> win;
    wb->GetContentDOMWindow(getter_AddRefs(win));
    if (win) focus->SetFocusedWindow(win);
  }
  nsCOMPtr<nsIDocShell> ds = GetDocShell(wb);
  if (ds) ds->SetIsActive(true);
}

void GoannaRenderPage::SetActive(bool active) {
  if (!mChrome || !mChrome->mBrowser) return;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return;
  bool was = false;
  ds->GetIsActive(&was);
  ds->SetIsActive(active);
  fprintf(stderr, "[jihad-page] docshell %s (was %s; timers and animation frames %s)\n",
          active ? "active" : "inactive", was ? "active" : "inactive", active ? "at full rate" : "throttled to a second");
}

// Crash-safe implicit form submission. We CANNOT use nsIDOMHTMLElement::DOMClick() — the engine
// forbids Click() from native code (nsGenericHTMLElement::Click() → IsCallerChrome() →
// SubjectPrincipal() MOZ_CRASHes with no JSContext on the stack), which was a latent daemon SIGSEGV
// on every submit-button activation. And a synthesized mousedown+mouseup fires the `click` event
// (so onclick handlers run) but NOT the submit DEFAULT ACTION in this offscreen embedding — the
// reason the crashing DOMClick was there at all. So replicate requestSubmit(): run constraint
// validation (honoring novalidate), dispatch a cancelable `submit` event so onsubmit runs and can
// preventDefault, then form->Submit() (which itself skips both validation and the submit event) only
// if it wasn't cancelled. Returns true iff a submission was actually issued (a nav is starting).
bool GoannaRenderPage::FireFormSubmit(nsIDOMHTMLFormElement* form) {
  if (!form) return false;
  bool noValidate = false; form->GetNoValidate(&noValidate);
  if (!noValidate) { bool valid = true; form->CheckValidity(&valid); if (!valid) return false; }
  bool proceed = true;   // becomes false iff an onsubmit handler calls preventDefault
  nsCOMPtr<nsIDOMDocument> doc;
  { nsCOMPtr<nsIDOMNode> fn = do_QueryInterface(form);
    if (fn) fn->GetOwnerDocument(getter_AddRefs(doc)); }
  nsCOMPtr<nsIDOMEventTarget> ftgt = do_QueryInterface(form);
  if (doc && ftgt) {
    nsCOMPtr<nsIDOMEvent> ev;
    if (NS_SUCCEEDED(doc->CreateEvent(NS_LITERAL_STRING("Events"), getter_AddRefs(ev))) && ev) {
      ev->InitEvent(NS_LITERAL_STRING("submit"), /*bubbles*/true, /*cancelable*/true);
      ftgt->DispatchEvent(ev, &proceed);
    }
  }
  if (!proceed) return false;
  form->Submit();
  return true;
}

// Monotonic-ish ms clock for the F-1 pen-pair/clickAt correlation window. CLOCK_MONOTONIC, so a
// wall-clock step (ntp, the device's clock coming up late) cannot make a fresh pair look ancient.
// int64_t, and the cast is INSIDE the multiply. long is 32-bit on this ARM target, so
// tv_sec*1000 overflows at 2^31 ms = 24.86 days of UPTIME and the value goes negative — the
// identical defect jihadNowMs() carried until session 7, on the monotonic clock instead of
// the wall clock, which is why that sweep missed it. Across the wrap `now - stamp` overflows
// to a small positive, so the <700 ms select-popup dedup and the <700 ms menu-tap dedup both
// read "recent" and start swallowing real taps. Casting the RESULT would not fix it.
static int64_t jihadInputNowMs() {
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

// Is `inner` the element `outer`, or inside it? Walks the DOM parent chain, which for XBL
// ANONYMOUS content (the html:input inside a XUL <textbox>) leads back to the bound element — so
// this answers "did the tap land on the thing that now has focus?" for exactly the case the tap
// classifier cannot see. Depth-capped as a cycle guard, like the anchor walks above.
static bool jihadIsSelfOrInside(nsIDOMElement* inner, nsIDOMElement* outer) {
  if (!inner || !outer) return false;
  nsCOMPtr<nsIDOMNode> n = do_QueryInterface(inner);
  nsCOMPtr<nsIDOMNode> o = do_QueryInterface(outer);
  for (int d = 0; n && d < 64; ++d) {
    if (n == o) return true;
    nsCOMPtr<nsIDOMNode> p; n->GetParentNode(getter_AddRefs(p)); n = p;
  }
  return false;
}

// Inside the DOCUMENT a tapped <iframe>/<frame> shows. A field in a frame is no DOM descendant
// of the frame element, so the walk above says "not inside" for exactly the control the engine
// focused through the tap: by finger 2026-10-25 (jihad-frame-field.html) the first tap on the
// framed field raised the keyboard (focus had CHANGED), the hide key dropped it, and the second
// tap on the same field — focus unchanged, the <iframe> the hit element — adopted nothing and
// the keyboard stayed down. One level of framing; a frame in a frame is not followed.
// The docshell of the document an <iframe>/<frame> element shows; null for anything else and for
// a frame in another process. By the frame loader, NOT GetContentDocument: called from here, with
// no script running, that asks for the subject principal and the engine aborts
// (nsContentUtils::SubjectPrincipal; the daemon died at a hold on a framed field, 2026-11-16).
static already_AddRefed<nsIDocShell> jihadFrameDocShell(nsIDOMElement* frameEl) {
  nsCOMPtr<nsIDocShell> ds;
  nsCOMPtr<nsIDOMHTMLIFrameElement> ifr = do_QueryInterface(frameEl);
  nsCOMPtr<nsIDOMHTMLFrameElement> fr = do_QueryInterface(frameEl);
  if (!ifr && !fr) return ds.forget();
  nsCOMPtr<nsIFrameLoaderOwner> flo = do_QueryInterface(frameEl);
  nsCOMPtr<nsIFrameLoader> fl; if (flo) flo->GetFrameLoaderXPCOM(getter_AddRefs(fl));
  if (fl) fl->GetDocShell(getter_AddRefs(ds));
  return ds.forget();
}
static bool jihadIsInsideFrameOf(nsIDOMElement* inner, nsIDOMElement* frameEl) {
  if (!inner || !frameEl) return false;
  nsCOMPtr<nsIDocShell> ds = jihadFrameDocShell(frameEl);
  nsCOMPtr<nsIContentViewer> cv; if (ds) ds->GetContentViewer(getter_AddRefs(cv));
  nsCOMPtr<nsIDOMDocument> fd; if (cv) cv->GetDOMDocument(getter_AddRefs(fd));
  if (!fd) return false;
  nsCOMPtr<nsIDOMDocument> od; inner->GetOwnerDocument(getter_AddRefs(od));
  return od && od == fd;
}

// The element the focus manager currently reports, as a bare pointer for IDENTITY COMPARISON
// ONLY (F-7 / F-1). Never dereferenced — by the time it is compared the element may be gone.
static const void* jihadFocusedPtr() {
  nsCOMPtr<nsIFocusManager> fm = do_GetService("@mozilla.org/focus-manager;1");
  if (!fm) return nullptr;
  nsCOMPtr<nsIDOMElement> foc; fm->GetFocusedElement(getter_AddRefs(foc));
  return foc.get();
}

// ── F-2/F-3 — DELIVERY DETECTION, because STATE cannot tell the two cases apart ───────────────
// The checkbox fallback used to infer "the engine did not act" from `checked` being unchanged.
// It is not inferable: UXP PRE-toggles the control and REVERTS the toggle when the click comes
// back eConsumeNoDefault (HTMLInputElement.cpp:4483-4505), so a preventDefault()ed click and a
// click that never arrived leave byte-identical state — and the fallback then force-flipped a
// control the page had deliberately refused, firing phantom input/change. The submit fallback had
// the same shape: "nothing started loading" includes every legitimate refusal (onsubmit returning
// false, a preventDefault()ed click), so it re-ran exactly what the engine declined.
// The …ToWindow dispatch passes nullptr for aPreventDefault, so the status is not available that
// way. Instead OBSERVE the click: a one-shot capture-phase listener on the control answers the
// only question the fallback may act on — did a click reach this control AT ALL. `defaultPrevented`
// is read off the retained event AFTER dispatch returns (at capture time it is not final yet); it
// is logged for diagnosis, never used to hand-activate.
class ClickProbe final : public nsIDOMEventListener {
public:
  NS_DECL_ISUPPORTS
  NS_IMETHOD HandleEvent(nsIDOMEvent* aEvent) override {
    mSaw = true;
    mEvent = aEvent;   // retain: the flags on it stay readable after the dispatch unwinds
    return NS_OK;
  }
  bool Saw() const { return mSaw; }
  bool DefaultPrevented() const {
    bool p = false; if (mEvent) mEvent->GetDefaultPrevented(&p); return p;
  }
private:
  ~ClickProbe() {}
  bool mSaw = false;
  nsCOMPtr<nsIDOMEvent> mEvent;
};
NS_IMPL_ISUPPORTS(ClickProbe, nsIDOMEventListener)

void GoannaRenderPage::MouseEvent(const char* type, int x, int y, int button) {
  if (!mChrome) return;
  // A press on the offered form values (FormFillTap) is not the page's: the list is a picture over the page, and the
  // press would land on whatever lies under it (a link, or anything that takes the focus from the field). The whole
  // press is swallowed, with no click recorded for ClickAt to pair with; the tap gesture that follows acts on the list.
  if (strcmp(type, "mousedown") == 0) {
    mFormFillPress = FormFillTap(x, y, false) != 0;
    if (mFormFillPress) {
      mRawDownMs = 0; mRawClickMs = 0;
      mFormFillPressMs = jihadInputNowMs(); mFormFillPressX = x; mFormFillPressY = y;
      return;
    }
  } else if (mFormFillPress && (strcmp(type, "mousemove") == 0 || strcmp(type, "mouseup") == 0)) {
    if (strcmp(type, "mouseup") == 0) mFormFillPress = false;
    return;
  }
  // (asked before ActivateContent: that focuses the top window, which takes the focus from a field in a frame, and the
  // list goes with its field's focus: found on the device 2026-11-21, a list under a framed field never took a tap)
  ActivateContent(mChrome->mBrowser);
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return;
  bool ret = false;
  NS_ConvertUTF8toUTF16 t(type);
  // F-1 bookkeeping, BEFORE the dispatch (the focus snapshot has to predate it). A down+up pair
  // that lands within kRawTapSlop of each other is a TAP, and since T-067 the engine synthesises a
  // real click from it — including the default action. Record that so the clickAt the adapter
  // sends for the same tap does not activate the element a second time. A pair that ends far from
  // its down is a drag: the adapter sends no tap gesture for it and the engine synthesises no
  // click, so nothing is recorded.
  const int kRawTapSlop = 16;                     // content px; adapter drag hysteresis is 4
  if (strcmp(type, "mousedown") == 0) {
    mRawDownX = x; mRawDownY = y; mRawDownMs = jihadInputNowMs(); mRawClickMs = 0;
    mRawFocusBefore = jihadFocusedPtr();
  } else if (strcmp(type, "mouseup") == 0) {
    int64_t now = jihadInputNowMs();
    int dx = x - mRawDownX, dy = y - mRawDownY;
    if (mRawDownMs && (now - mRawDownMs) < 4000 && (dx * dx + dy * dy) <= kRawTapSlop * kRawTapSlop) {
      mRawClickX = x; mRawClickY = y; mRawClickMs = now;
    }
    mRawDownMs = 0;
  }
  // Pass explicit buttons (_argc=6): the left button is held for down/move, released
  // (0) for up. With _argc=0 the impl derives buttons from aButton for BOTH, so a
  // mouseup reports the button still held and the press/release may not register.
  // a move with no press held is the pointer hovering (T-576: the move before an unlocked tap's press), not a drag
  int32_t buttons = (strcmp(type, "mouseup") == 0) ? 0 : (strcmp(type, "mousemove") == 0 && !mRawDownMs) ? 0 : 1;
  // ToWindow: routed via the presShell, not the widget (T-067). No preventDefault out-param.
  (void)ret;
  engine_calls::MouseEventToWindow(u, t, (float)x, (float)y, button, /*clickCount*/1, /*mods*/0, buttons);
}

// ── F-1 — ONE TAP MUST DELIVER ONE CLICK SEQUENCE ─────────────────────────────────────────────
//
// A device tap reaches this daemon TWICE. The adapter's pen path sends asyncCmdMouseEvent(down)
// then (up) whenever `shouldPassInputEvents()` is true — which is "the content fits the viewport
// AND the meta-viewport is non-scalable", i.e. most mobile-optimised pages, NOT only when the tap
// hits a known interactive rect — and Jihad's single-tap gesture separately sends asyncCmdClickAt.
// Before T-067 the raw pair was discarded by the un-attached PuppetWidget, so only clickAt acted
// and nobody noticed. Now both act: a checkbox toggles twice (net zero, two `change` events), a
// form submits twice, and a link tap starts two loads that abort each other (NS_BINDING_ABORTED).
// Reproduced on the desktop harness — xul_test phase K2 came back UNCHECKED before this fix.
//
// WHERE THE DEDUP LIVES, and why here rather than in the adapter:
//   * The adapter could suppress its tap->clickAt when it forwarded the pen pair, and that is
//     exact (it knows what it sent). But it throws away everything clickAt does that the raw pair
//     does not — hit-test, the near-miss link touch target, the VKB editable classification, the
//     crash-safe deferral to the guarded pump — on precisely the pages where the pen path is live.
//     It is also UNTESTABLE without the device: no desktop harness runs the adapter.
//   * Here, the daemon keeps all of that and drops only the DUPLICATE DOM DISPATCH. It covers any
//     client that sends both (all three UI variants share one adapter, plus the inject channel),
//     it survives the adapter's condition changing, and — decisive — xul_test phase K exercises it
//     on the desktop, so the fix is proven before it ever reaches hardware.
//   * Cost: four ints and a timestamp. The correlation is not a guess: the record is CONSUMED by
//     the first clickAt after it, so a stale pair can never suppress a later tap.
//
// WHICH PATH WINS: the raw pair, necessarily — it is delivered first and cannot be recalled. That
// is also the correct browser sequence (mousedown, mouseup, click). Measured (xul_test K1/K3) that
// the pair alone activates a checkbox AND navigates an <a href> via the engine's own default
// action, so nothing is lost by standing down here.
// The referrer a link the daemon follows ON THE PAGE'S BEHALF carries — what the engine would
// have sent had it followed the link itself: none for rel="noreferrer" or a no-referrer policy;
// else the policy from the link's referrerpolicy attribute, else the document's last
// <meta name="referrer">, else the default (necko applies no-referrer-when-downgrade). The
// referrer is the link's own document. NOT seen from here: a Referrer-Policy HTTP header on the
// document — the default stands in for it (a known gap; a content navigation the engine starts
// itself carries the engine's exact referrer, see OnStateChange).
// A referrer-policy token, ASCII-lowercased and trimmed, to nsIHttpChannel's constant; `legacy`
// also takes the <meta> spellings. kUnset when it names no policy. (Local rather than
// mozilla/net/ReferrerPolicy.h: that header lowercases through an engine-internal symbol
// libxul does not export to an embedder.)
static const uint32_t kJihadRPUnset = 0xFFFFFFFFu;
static uint32_t jihadReferrerPolicy(const nsAString& value, bool legacy) {
  NS_ConvertUTF16toUTF8 v8(value);
  std::string v = v8.get();
  for (char& c : v) c = (char)tolower((unsigned char)c);
  size_t a = v.find_first_not_of(" \t\n\r\f"), b = v.find_last_not_of(" \t\n\r\f");
  v = (a == std::string::npos) ? std::string() : v.substr(a, b - a + 1);
  if (v == "no-referrer" || (legacy && v == "never")) return nsIHttpChannel::REFERRER_POLICY_NO_REFERRER;
  if (v == "origin") return nsIHttpChannel::REFERRER_POLICY_ORIGIN;
  if (v == "no-referrer-when-downgrade" || (legacy && v == "default")) return nsIHttpChannel::REFERRER_POLICY_NO_REFERRER_WHEN_DOWNGRADE;
  if (v == "origin-when-cross-origin" || (legacy && v == "origin-when-crossorigin")) return nsIHttpChannel::REFERRER_POLICY_ORIGIN_WHEN_XORIGIN;
  if (v == "unsafe-url" || (legacy && v == "always")) return nsIHttpChannel::REFERRER_POLICY_UNSAFE_URL;
  if (v == "same-origin") return nsIHttpChannel::REFERRER_POLICY_SAME_ORIGIN;
  if (v == "strict-origin") return nsIHttpChannel::REFERRER_POLICY_STRICT_ORIGIN;
  if (v == "strict-origin-when-cross-origin") return nsIHttpChannel::REFERRER_POLICY_STRICT_ORIGIN_WHEN_XORIGIN;
  return kJihadRPUnset;
}

static void jihadLinkReferrer(nsIDOMElement* anchor, std::string* referrer, uint32_t* policy) {
  referrer->clear(); *policy = nsIHttpChannel::REFERRER_POLICY_DEFAULT;
  if (!anchor) return;
  {
    nsAutoString rel; anchor->GetAttribute(NS_LITERAL_STRING("rel"), rel);
    NS_ConvertUTF16toUTF8 r8(rel);
    std::string r = std::string(" ") + r8.get() + " ";
    for (char& c : r) { c = (char)tolower((unsigned char)c); if (c == '\t' || c == '\n' || c == '\r' || c == '\f') c = ' '; }
    if (r.find(" noreferrer ") != std::string::npos) return;
  }
  uint32_t p = kJihadRPUnset;
  nsAutoString attr; anchor->GetAttribute(NS_LITERAL_STRING("referrerpolicy"), attr);
  if (!attr.IsEmpty()) p = jihadReferrerPolicy(attr, false);
  nsCOMPtr<nsIDOMDocument> doc; { nsCOMPtr<nsIDOMNode> n = do_QueryInterface(anchor); if (n) n->GetOwnerDocument(getter_AddRefs(doc)); }
  if (p == kJihadRPUnset && doc) {
    nsCOMPtr<nsIDOMNodeList> metas; doc->GetElementsByTagName(NS_LITERAL_STRING("meta"), getter_AddRefs(metas));
    uint32_t n = 0; if (metas) metas->GetLength(&n);
    for (uint32_t i = 0; i < n && i < 256; ++i) {
      nsCOMPtr<nsIDOMNode> nd; metas->Item(i, getter_AddRefs(nd));
      nsCOMPtr<nsIDOMElement> m = do_QueryInterface(nd);
      if (!m) continue;
      nsAutoString name; m->GetAttribute(NS_LITERAL_STRING("name"), name);
      if (!name.LowerCaseEqualsLiteral("referrer")) continue;
      nsAutoString content; m->GetAttribute(NS_LITERAL_STRING("content"), content);
      uint32_t mp = jihadReferrerPolicy(content, true);
      if (mp != kJihadRPUnset) p = mp;          // the last one processed wins
    }
  }
  if (p == nsIHttpChannel::REFERRER_POLICY_NO_REFERRER) return;
  *policy = (p == kJihadRPUnset) ? nsIHttpChannel::REFERRER_POLICY_DEFAULT : p;
  if (doc) {
    nsAutoString du; doc->GetDocumentURI(du);
    NS_ConvertUTF16toUTF8 d8(du);
    referrer->assign(d8.get());
  }
}

void GoannaRenderPage::ClickAt(int x, int y, int numClicks) {
  if (!mChrome) return;
  mChrome->mHeldEditable = nullptr;   // T-691: a click anywhere ends what the hold before it kept
  mChrome->mUserInteracted = true;   // Atlas autofocus gate: a real tap unlocks VKB raises
  // The offered form values first (FormFillTap), before ActivateContent (MouseEvent says why): a tap on one is not a
  // tap on the page under it. The field keeps the
  // focus and the keyboard stays as it is. A value put in the field came with its own `change`, so the edit this
  // daemon was tracking for that field is settled (FlushPendingChangeEvent would send a second one when it is left).
  // A press swallowed on the list a moment ago at this point was this tap's own: if the list has gone or shrunk since
  // (a search answered, the field blurred), the tap is still not a tap on the page that was under it.
  bool pressWasOnList = false;
  if (mFormFillPressMs) {
    const int64_t age = jihadInputNowMs() - mFormFillPressMs;
    const int pdx = x - mFormFillPressX, pdy = y - mFormFillPressY;
    pressWasOnList = age >= 0 && age <= 1500 && (pdx * pdx + pdy * pdy) <= 24 * 24;
    mFormFillPressMs = 0;
  }
  const int ff = FormFillTap(x, y, true);
  if (ff || pressWasOnList) {
    fprintf(stderr, "[jihad-bs] clickAt (%d,%d) on the offered form values: %s\n", x, y,
            ff == 2 ? "one taken" : ff ? "handled" : "the list went under the finger, the tap dropped");
    if (!mChrome) return;   // the page's input and change handlers ran
    if (ff == 2 && mChrome->mEditedEl == mChrome->mFocusedEditable) {
      mChrome->mEditedEl = nullptr; mChrome->mEditedBaseline.Truncate(); mChrome->mPendingInputEl = nullptr;
    }
    mRawClickMs = 0;
    return;
  }
  ActivateContent(mChrome->mBrowser);   // offscreen widget needs explicit activation (see above)
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return;
  // Did the pen path already deliver a complete click for THIS tap? Window: the adapter sends the
  // tap gesture immediately after pen-up and the daemon defers clickAt to the next ~10ms tick, so
  // a real pairing is tens of ms; 1s is slack for a loaded device, still far below any plausible
  // second deliberate tap on the same pixel. The record is consumed either way — an unmatched
  // clickAt means the correspondence is broken, and a kept record could then suppress a real tap.
  bool rawClickDelivered = false;
  if (mRawClickMs) {
    int64_t age = jihadInputNowMs() - mRawClickMs;
    int dx = x - mRawClickX, dy = y - mRawClickY;
    const int kSlop = 24;   // content px between the pen-up point and the gesture's tap point
    rawClickDelivered = (age >= 0 && age <= 1000) && (dx * dx + dy * dy) <= kSlop * kSlop;
    mRawClickMs = 0;
  }
  if (rawClickDelivered)
    fprintf(stderr, "[jihad-bs] clickAt (%d,%d): pen path already delivered this tap's click — "
                    "no second activation (F-1)\n", x, y);

  // --- open popups own their pixels, and the tap that opened them ------------------
  // An OPEN popup is a separate display root, invisible to the content document's
  // elementFromPoint: measured, a tap on the tools menu's first row resolved to the
  // <vbox> UNDERNEATH it. So taps inside a popup are dispatched to the popup instead.
  //
  // This sits AFTER the F-1 dedup on purpose. One physical tap arrives TWICE (the raw
  // pen path and the gesture single-tap), and with the popup path above that dedup the
  // second delivery re-hit the anchor button and toggled the menu straight back shut —
  // the user-visible "it opens for a second and then dismisses itself" (device
  // 2026-08-03). Both duplicates must be suppressed:
  //   - a duplicate landing INSIDE the popup would activate an item the user only
  //     opened the menu over;
  //   - a duplicate landing on the ANCHOR would close what the first tap just opened.
  // The anchor case needs its own guard because the popup swallows neither: the anchor
  // is outside the popup box.
  const int64_t nowMs = jihadInputNowMs();
  // "The duplicate of the tap that opened a menu": recent, and at the same point within
  // the same slop the F-1 pen/gesture pairing uses (the two deliveries of one physical tap
  // can differ by a pixel or two). Anything else — including a deliberate second tap a
  // moment later — is a real tap and must act normally.
  const int kMenuSlop = 24;
  const int mdx = x - mPopupOpenX, mdy = y - mPopupOpenY;
  const bool duplicateOfMenuTap =
      mPopupOpenMs && (nowMs - mPopupOpenMs) < 700 &&
      (rawClickDelivered || (mdx * mdx + mdy * mdy) <= kMenuSlop * kMenuSlop);
  if (jihad_offscreen_popup_mouse) {
    double cssX = x, cssY = y;
    double Z = (mRenderZoom >= 0.05 && mRenderZoom <= 20.0) ? mRenderZoom : 1.0;
    // x,y are ALREADY viewport CSS px — the caller's docToViewport divided by the zoom and took
    // the pan off. A popup is positioned in document CSS px, so only the pan goes back on. This
    // line used to divide by the zoom a second time: measured on the device 2026-10-01 at the
    // 0.78 fit zoom about:addons gets in portrait, a tap on the menu's second item at CSS 601,73
    // reached the popup as `doc=766.9,93.2 -> popup-local 330,52` — the far edge of a different
    // row. At zoom 1 the division was a no-op, which is the only zoom it had been tried at.
    if (Z != 1.0) { cssX = x + mPanX; cssY = y + mPanY; }
    // Probe-only (move) first: it tells us the point is inside a popup WITHOUT
    // activating anything, so a duplicate tap can be dropped rather than acted on.
    if (jihad_offscreen_popup_mouse(0, cssX, cssY)) {
      // Inside the popup. Drop ONLY a duplicate — a fast but deliberate tap on a menu item
      // right after opening the menu is exactly how a menu is used, and must go through.
      if (duplicateOfMenuTap) {
        fprintf(stderr, "[jihad-bs] clickAt (%d,%d) inside a popup — duplicate tap dropped\n", x, y);
        return;
      }
      jihad_offscreen_popup_mouse(1, cssX, cssY);   // down
      jihad_offscreen_popup_mouse(2, cssX, cssY);   // up -> the menuitem's command
      mPopupOpenMs = 0;                             // the popup acted; it is closing
      fprintf(stderr, "[jihad-bs] clickAt (%d,%d) went to an open popup\n", x, y);
      return;
    }
    // Outside every popup. If one opened a moment ago and this is the duplicate of the
    // very tap that opened it, dropping it keeps the menu up.
    if (duplicateOfMenuTap) {
      fprintf(stderr, "[jihad-bs] clickAt (%d,%d): duplicate of the tap that opened a popup — "
                      "dropped so the popup stays up\n", x, y);
      return;
    }
    // A real tap outside an open menu means "close it", and nothing else does that here:
    // rollup normally rides on a native mouse capture the popup's widget takes, which this
    // headless embedding has no equivalent of. Roll up explicitly and consume the tap —
    // consuming matches every desktop toolkit (the click that dismisses a menu does not
    // also actuate what is under it) and avoids acting on a control the menu was covering.
    if (jihad_offscreen_popup_rollup && jihad_offscreen_popup_rollup()) {
      fprintf(stderr, "[jihad-bs] clickAt (%d,%d) outside an open popup — rolled it up\n", x, y);
      mPopupOpenMs = 0;
      return;
    }
  }
  // Resolve the tap target FIRST. This offscreen embedding does NOT run the click
  // default-action (confirmed on device: taps land on <A> but the anchor never
  // navigates on its own). Dispatch by target:
  //   - a real link (<a href> to http/https/ftp/file) -> navigate directly via the
  //     daemon's own load path (LoadUrl). Do ONLY this for a link: dispatching the
  //     mouse events / DOMClick as well made the anchor ALSO start a load, and the two
  //     competing loads cancelled each other (NS_BINDING_ABORTED) so nothing navigated.
  //   - anything else -> mouse events + DOM click() so buttons / form controls / JS
  //     onclick handlers activate.
  nsCOMPtr<nsIDOMElement> el = engine_calls::ElementAt(u, (float)x, (float)y);
  // Walk up to the nearest <a href> ancestor (the tap often lands on inline content
  // inside the anchor). The parent chain terminates at the document (null parent); the
  // depth cap is just a cycle guard for a malformed tree.
  nsAutoString href;
  nsCOMPtr<nsIDOMElement> anchorEl;   // the <a> the href came from (its referrer rules)
  nsCOMPtr<nsIDOMNode> node = do_QueryInterface(el);
  for (int depth = 0; node && depth < 256 && href.IsEmpty(); ++depth) {
    nsCOMPtr<nsIDOMHTMLAnchorElement> a = do_QueryInterface(node);
    if (a) { a->GetHref(href); if (!href.IsEmpty()) anchorEl = do_QueryInterface(node); }
    if (href.IsEmpty()) { nsCOMPtr<nsIDOMNode> p; node->GetParentNode(getter_AddRefs(p)); node = p; }
  }
  // Touch-target tolerance: a small link is easy to miss by a few px (the tap lands on the
  // surrounding text/heading/<html>). If the exact point found no link AND it did not land on an
  // interactive control (never hijack a tap meant for a form field/button), search a small radius
  // for the nearest <a href> and follow it. NodesFromRect returns nodes topmost-first.
  if (href.IsEmpty() && el) {
    nsAutoString dtag; el->GetTagName(dtag);
    std::string dt = NS_ConvertUTF16toUTF8(dtag).get();
    for (char& c : dt) c = (char)toupper((unsigned char)c);
    // Only expand the touch target when the tap clearly hit nothing — the root <html> or <body>
    // background. Do NOT expand over other elements (a <div role=button>, a custom control, a
    // heading with its own handler, etc.) or a slightly-off tap could hijack the intended element
    // and navigate to a nearby link instead (Codex F-246). Small radius keeps it to true near-misses.
    if (dt == "HTML" || dt == "BODY") {
      nsCOMPtr<nsIDOMNodeList> near = engine_calls::NodesAround(u, (float)x, (float)y, 10);
      uint32_t nn = 0; if (near) near->GetLength(&nn);
      for (uint32_t i = 0; i < nn && href.IsEmpty(); ++i) {
        nsCOMPtr<nsIDOMNode> nd; near->Item(i, getter_AddRefs(nd));
        for (int d = 0; nd && d < 64 && href.IsEmpty(); ++d) {
          nsCOMPtr<nsIDOMHTMLAnchorElement> a = do_QueryInterface(nd);
          if (a) { a->GetHref(href); if (!href.IsEmpty()) anchorEl = do_QueryInterface(nd); }
          if (href.IsEmpty()) { nsCOMPtr<nsIDOMNode> p; nd->GetParentNode(getter_AddRefs(p)); nd = p; }
        }
      }
    }
  }
  NS_ConvertUTF16toUTF8 hrefUtf8(href);
  const char* h = hrefUtf8.get();
  // A single tap on a real external link navigates directly (the click default-action is
  // inert offscreen). numClicks!=1 (double-tap etc.) falls through to the mouse/DOMClick
  // path rather than direct-navigating (L-2).
  bool navigable = numClicks == 1 && h &&
      (strncmp(h, "http://", 7) == 0 || strncmp(h, "https://", 8) == 0 ||
       strncmp(h, "ftp://", 6) == 0 || strncmp(h, "file://", 7) == 0);
  // Same-document fragment link (#frag): GetHref resolves to absolute, so "#frag" becomes
  // "<current-sans-frag>#frag". A full openUrl would restart the load lifecycle (stuck
  // overlay, wrong history); route it to the in-page click path instead (M-1).
  if (navigable) {
    const char* hash = strchr(h, '#');
    if (hash) {
      std::string cur = CurrentUri();
      size_t cf = cur.find('#');
      std::string curBase = (cf == std::string::npos) ? cur : cur.substr(0, cf);
      if (curBase == std::string(h, hash - h)) navigable = false;
    }
  }
  nsAutoString tag; if (el) el->GetTagName(tag);
  fprintf(stderr, "[jihad-bs] clickAt (%d,%d) <%s> href=%s nav=%d\n",
          x, y, el ? NS_ConvertUTF16toUTF8(tag).get() : "null", navigable ? jihad::LogUri(h).c_str() : "-", navigable);
  // A tap anywhere but the field being typed into commits that field FIRST: `change` before the
  // click, the order a browser gives a page. A Save button's handler reads what the field's
  // change handler stored, and a link navigates away, after which there is nobody to tell.
  if (mChrome->mEditedEl && el != mChrome->mEditedEl) {
    FlushPendingChangeEvent(true);
    if (!mChrome) return;
  }
  if (navigable) {
    // F-1: if the pen pair already delivered this tap's click, the ENGINE has already started the
    // anchor's load (measured — xul_test K3 ends on the link target with no clickAt involved).
    // Recording it here as well would openUrl the same href a second time: two loads racing, which
    // is the NS_BINDING_ABORTED failure the comment below was written about. Just do the VKB
    // bookkeeping the navigation implies.
    if (rawClickDelivered) {
      fprintf(stderr, "[jihad-bs] clickAt: link already navigated by the pen path — not re-driving\n");
      if (mEditorFocused) { mEditorFocused = false; mEditorFocusDirty = true; }
      return;
    }
    // Record the target; BrowserPageGoanna::pump drains it (TakeClickNav) and navigates
    // via openUrl on the tick. Navigating here (inside the click flow) either stalls the
    // load or, done synchronously in the socket callback, re-enters + crashes. Skip the
    // mouse events for a link too — they made the anchor start its own (aborting) load.
    mClickNavUrl = h;
    jihadLinkReferrer(anchorEl, &mClickNavReferrer, &mClickNavPolicy);
    if (mChrome) {
      mChrome->mClickTrigger = nullptr;
      nsCOMPtr<nsIDOMNode> an = do_QueryInterface(anchorEl);
      nsCOMPtr<nsIDOMDocument> ad; if (an) an->GetOwnerDocument(getter_AddRefs(ad));
      nsCOMPtr<nsIScriptObjectPrincipal> sop = do_QueryInterface(ad);
      if (sop) mChrome->mClickTrigger = sop->GetPrincipal();
    }
    if (mEditorFocused) { mEditorFocused = false; mEditorFocusDirty = true; }  // page change -> hide VKB
    return;
  }
  // --- <select> dropdown -> CARD-NATIVE popup (Atlas model). A tap on a dropdown <select>
  // must NOT dispatch a normal click: the engine would open its own XUL/native combobox
  // popup, which in this offscreen embedding is created 0x0 and never painted (a separate
  // display root — see impl-menupopup-2026-08-02.md). Instead read the options straight
  // from the DOM, serialize them, and hand them to the card, which shows a native list and
  // sends the choice back via popupMenuSelect (asyncCmdPopupMenuSelect). This is exactly the
  // BrowserAdapter msgPopupMenuShow/selectPopupMenuItem contract inherited from isis, and is
  // the good-webOS-citizen path Atlas uses. Multi-selects and list-boxes (size>1) render
  // inline and are left to the normal click path. ---
  {
    nsCOMPtr<nsIDOMHTMLSelectElement> sel;
    nsCOMPtr<nsIDOMNode> n = do_QueryInterface(el);
    for (int d = 0; n && d < 32 && !sel; ++d) {
      sel = do_QueryInterface(n);
      if (!sel) { nsCOMPtr<nsIDOMNode> p; n->GetParentNode(getter_AddRefs(p)); n = p; }
    }
    if (sel) {
      bool multiple = false; uint32_t size = 0; bool disabled = false;
      sel->GetMultiple(&multiple); sel->GetSize(&size); sel->GetDisabled(&disabled);
      if (!disabled && !multiple && size <= 1) {
        // A dropdown <select>: hand it to the card popup (BuildSelectPopup queues it, or a
        // dedup skips a duplicate). EITHER WAY return — never fall through to the normal
        // click/VKB path, which would dispatch a mouse click that just focus-rings the
        // <select> (device 2026-08-03: "box around Apple") and can open the engine's own
        // 0x0 combobox.
        BuildSelectPopup(sel);
        return;
      }
    }
  }
  // --- VKB editable detection. Compute editability from the tapped element BEFORE the
  // click, using the tag name + "type" ATTRIBUTE via nsIDOMElement (known-good QI —
  // ElementFromPoint returned it). Do NOT depend on nsIDOMHTMLInputElement/GetType
  // (review #6 F-002). Skip readonly/disabled fields (F-010). ---
  // If the tap is on a <label> (or inside one), the control it labels is what a real click
  // would activate — and a label for a TEXT field focuses that field, which crashes headless
  // (editable focus). Resolve the label's control and detect editability on IT, so the tap
  // raises the VKB instead of DOMClick-ing into the crash (review #7 P1).
  nsCOMPtr<nsIDOMElement> effEl = el;
  {
    nsCOMPtr<nsIDOMNode> n = do_QueryInterface(el);
    for (int d = 0; n && d < 32; ++d) {
      nsCOMPtr<nsIDOMHTMLLabelElement> lab = do_QueryInterface(n);
      if (lab) {
        nsCOMPtr<nsIDOMHTMLElement> ctrl; lab->GetControl(getter_AddRefs(ctrl));
        nsCOMPtr<nsIDOMElement> ctrlEl = do_QueryInterface(ctrl);
        if (ctrlEl) effEl = ctrlEl;
        break;
      }
      nsCOMPtr<nsIDOMNode> p; n->GetParentNode(getter_AddRefs(p)); n = p;
    }
  }
  bool editable = false;
  {
    nsAutoString effTag; if (effEl) effEl->GetTagName(effTag);
    std::string tg = effEl ? std::string(NS_ConvertUTF16toUTF8(effTag).get()) : std::string();
    for (char& c : tg) c = (char)toupper((unsigned char)c);
    bool ro = false, dis = false;
    if (effEl) { effEl->HasAttribute(NS_LITERAL_STRING("readonly"), &ro);
                 effEl->HasAttribute(NS_LITERAL_STRING("disabled"), &dis); }
    if (effEl && tg == "TEXTAREA") {
      editable = !ro && !dis;
    } else if (effEl && tg == "INPUT") {
      nsAutoString typeAttr; effEl->GetAttribute(NS_LITERAL_STRING("type"), typeAttr);
      std::string ty = std::string(NS_ConvertUTF16toUTF8(typeAttr).get());
      for (char& c : ty) c = (char)tolower((unsigned char)c);
      const char* ts = ty.c_str();
      bool textlike = !*ts || !strcmp(ts, "text") || !strcmp(ts, "search") || !strcmp(ts, "email") ||
                      !strcmp(ts, "url") || !strcmp(ts, "tel") || !strcmp(ts, "number") ||
                      !strcmp(ts, "password");
      editable = textlike && !ro && !dis;
    }
    if (!editable && effEl) {   // a contentEditable region (rich text editors)
      nsCOMPtr<nsIDOMHTMLElement> h2 = do_QueryInterface(effEl);
      if (h2) { bool ce = false; h2->GetIsContentEditable(&ce); editable = ce; }
    }
  }
  // Log the detection + update the editor-focus state BEFORE any click, so the VKB
  // decision is recorded even if a later engine call faults (and so the crash-prone click
  // path below is never taken for an editable).
  fprintf(stderr, "[jihad-bs] vkb tag=[%s] editable=%d was=%d\n",
          el ? NS_ConvertUTF16toUTF8(tag).get() : "null", editable, mEditorFocused);
  // (Re)assert the VKB state on every tap. For an editable tap ALWAYS emit msgEditorFocused(true),
  // even if we already thought it was focused (was=1): the user may have dismissed the keyboard
  // (webOS swipe-down / the VKB's own hide) without the daemon knowing, so a re-tap must re-raise
  // it. For a non-editable tap, hide the VKB only if it was up.
  if (editable) { mEditorFocused = true; mEditorFieldType = 0; mEditorFocusDirty = true; }
  else if (mEditorFocused) { mEditorFocused = false; mEditorFocusDirty = true; }

  if (editable) {
    // Editable field: pump() emits msgEditorFocused(true) to raise the VKB. Remember the field as
    // the type target, then FOCUS it so the engine shows a real, visible caret. Focusing an editable
    // is crash-free in the headless/offscreen build after UXP patch 0010 (validated on-device) — the
    // earlier "focus crashes the daemon" behaviour was the pre-0010 mTabChild null-deref. The caret
    // lands at a sane default; the user repositions it with the arrow keys (exact tap-to-offset would
    // need a non-navigating layout hit-test — a javascript: URL flashes the isis loading overlay).
    // Remember the scroll position before focusing: Focus() scrolls the field into view, but the
    // user just tapped it so it is already on-screen — that scroll only cuts the top of the page off
    // (e.g. google's logo) when the VKB shrinks the viewport. Restore it afterwards. window.scrollTo
    // is overlay-free (unlike a javascript: URL that does editor work), so no white flash.
    int svScrollX = 0, svScrollY = 0; GetScrollXY(&svScrollX, &svScrollY);
    mChrome->mFocusedEditable = effEl;
    nsCOMPtr<nsIDOMHTMLElement> hedit = do_QueryInterface(effEl);
    if (hedit) hedit->Focus();
    ActivateEditorCaret();   // make the caret actually paint (activate window + solid caret)
    // F-225: Focus() can run a page focus handler that moves focus to a DIFFERENT field (e.g. a
    // wrapper redirects to a hidden proxy input). Retarget the edit target to whatever is ACTUALLY
    // focused if that is itself an <input>/<textarea>, so the visible caret and the keystroke target
    // never diverge. If the handler instead moved focus to a NON-text control, clear the target so a
    // keystroke can't silently mutate the tapped-but-now-unfocused field (Codex F-270/F-292). Focus
    // going nowhere (null) leaves the tapped field as the target.
    {
      nsCOMPtr<nsIFocusManager> fm = do_GetService("@mozilla.org/focus-manager;1");
      if (fm) {
        nsCOMPtr<nsIDOMElement> foc; fm->GetFocusedElement(getter_AddRefs(foc));
        foc = edHostControl(foc);
        if (foc && foc != effEl) {
          if (edIsTextInput(foc)) {
            mChrome->mFocusedEditable = foc;
          } else {
            // Focus went to a non-text control: no editable target, so also LOWER the VKB we were about
            // to raise — otherwise the keyboard stays up over a field it can't edit (Codex F-326).
            mChrome->mFocusedEditable = nullptr;
            mEditorFocused = false; mEditorFieldType = 0; mEditorFocusDirty = true;
          }
        }
      }
    }
    // NB: do NOT position the caret at the tap via a javascript: URL here — a javascript: LoadURI
    // runs through the docShell load machinery and flashes the isis loading overlay (the page
    // "whites out" on every tap). Focus() leaves the caret at a sane default; the user positions
    // it with the arrow keys. Exact tap-to-offset needs a non-navigating hit-test (future work).
    // Undo the focus-induced scroll so the page top stays visible under the keyboard (see above) —
    // but ONLY when the tapped field is in the upper part of the viewport, where it stays visible
    // above the VKB. For a field tapped low (which the VKB would cover), keep Focus()'s scroll so
    // the field is lifted above the keyboard instead of being restored back under it.
    int nx = 0, ny = 0; GetScrollXY(&nx, &ny);
    // Compare the tap's VIEWPORT y (content y minus the scroll offset), not the raw content y —
    // otherwise on a scrolled page a field near the top of the visible viewport has a large content
    // y and the restore is wrongly skipped (Codex F-247).
    if ((nx != svScrollX || ny != svScrollY) && mHeight > 0 && (y - svScrollY) < (mHeight * 55) / 100)
      ScrollTo(svScrollX, svScrollY);
    return;
  }
  // Non-editable tap: stop treating keystrokes as edits to a previously-tapped field. Without
  // this, mFocusedEditable stayed set after tapping away, so keyDown kept swallowing keys and
  // InsertText kept mutating the old field for the rest of the page's life (Jihad review F-164).
  mChrome->mFocusedEditable = nullptr;
  // Non-editable: dispatch mousedown+mouseup at the tap. On the same element these synthesize a
  // trusted `click` through the event-state manager — JS onclick handlers, :active, and focus all
  // fire. Do NOT call nsIDOMHTMLElement::DOMClick(): the engine forbids Click() from native code
  // (SubjectPrincipal() MOZ_CRASH with no JSContext on the stack) — it was a latent daemon SIGSEGV on
  // every non-anchor tap (see FireFormSubmit).
  bool navBefore = mChrome->mLinkClicked;
  bool ret = false;
  NS_ConvertUTF8toUTF16 down("mousedown"), up("mouseup");
  // (T-067/R6) The XUL-namespace test that used to live here — and the crash-avoidance SKIP of
  // both SendMouseEvent calls that it gated — are GONE. XUL was never a special case for INPUT
  // DELIVERY: the events were being discarded for every document type (see the dropped-event
  // analysis above), and XUL was simply the only content with no hand-written activation propping
  // it up. Nothing downstream branches on document namespace any more.
  // F-4, stated plainly: removing the skip is justified by the dropped-event chain and by the
  // desktop headless runs (xul_test — repeated taps on about:config, its tree, and about:addons
  // all survive). It is NOT backed by a device run, and the 2026-07-20 SIGSEGV that the skip was
  // added for has no confirmed cause — a dropped event cannot dump core, so either that
  // attribution was wrong or something device-specific is still unaccounted for. Taps on XUL are
  // therefore live again on a desktop-proven basis, not a device-proven one.
  // F-001 + T-067: a tapped checkbox/radio.
  //
  // This used to hand-flip `checked` BEFORE the synthetic click, because in this embedding the
  // click's default action never ran. Now that events reach the document (see the
  // ScopedWidget/ToWindow analysis above) the ENGINE toggles it, so flipping it ourselves as well
  // would toggle it TWICE and land back on the original state — turning the R1 fix into the exact
  // bug it was written to cure. So the hand-flip became a FALLBACK: remember the state, and only
  // apply it AFTER the click if the engine did not.
  //
  // Kept rather than deleted deliberately. The engine-side activation is proven on the desktop
  // headless build; if any device-specific difference stops it, this silently restores the
  // previously device-verified behaviour instead of regressing to a dead control. It costs one
  // bool comparison when the engine has already done the job.
  //
  // F-2: the trigger is NOT "checked is unchanged" any more. UXP pre-toggles the control and
  // REVERTS that toggle when the click returns eConsumeNoDefault (HTMLInputElement.cpp:4483-4505),
  // so a page that preventDefault()s the click leaves exactly the state a dropped click leaves,
  // and the old test force-flipped it and fired phantom input/change on a control the page had
  // deliberately refused. The fallback now runs only when NO CLICK WAS DELIVERED AT ALL (ClickProbe
  // above), which is the one condition it was written for and the one that state cannot express.
  nsCOMPtr<nsIDOMHTMLInputElement> pendingToggle; bool toggleWasChecked = false; bool toggleIsRadio = false;
  if (effEl) {
    nsAutoString effTag2; effEl->GetTagName(effTag2);
    std::string tg2 = NS_ConvertUTF16toUTF8(effTag2).get();
    for (char& c : tg2) c = (char)toupper((unsigned char)c);
    if (tg2 == "INPUT") {
      nsAutoString it2; effEl->GetAttribute(NS_LITERAL_STRING("type"), it2);
      std::string its2 = NS_ConvertUTF16toUTF8(it2).get();
      for (char& c : its2) c = (char)tolower((unsigned char)c);
      if (its2 == "checkbox" || its2 == "radio") {
        nsCOMPtr<nsIDOMHTMLInputElement> cb = do_QueryInterface(effEl);
        bool dis = false; if (cb) cb->GetDisabled(&dis);          // F-007: catches <fieldset disabled>
        if (cb && !dis) {
          cb->GetChecked(&toggleWasChecked);
          pendingToggle = cb; toggleIsRadio = (its2 == "radio");
        }
      }
    }
  }
  // F-2/F-3: watch for the click on the element the fallbacks would act on. Capture phase, so a
  // content handler calling stopPropagation() cannot hide the click from us and trick a fallback
  // into re-activating. Registered only when we are about to dispatch — if the pen path already
  // delivered (F-1) there is nothing of ours to observe, and `clickDelivered` is true by fiat.
  const void* focBefore = jihadFocusedPtr();   // F-7: focus BEFORE the dispatch (compared only)
  RefPtr<ClickProbe> probe;
  nsCOMPtr<nsIDOMEventTarget> probeTarget = do_QueryInterface(effEl);
  if (probeTarget && !rawClickDelivered) {
    probe = new ClickProbe();
    probeTarget->AddEventListener(NS_LITERAL_STRING("click"), probe, true);
  }
  if (rawClickDelivered) {
    // F-1: the adapter's pen pair already produced a real click here (down, up, click — the
    // browser sequence). Dispatching our own pair would be the SECOND one.
    fprintf(stderr, "[jihad-bs] mouseSend <%s> at %d,%d : SKIPPED, pen path already clicked (F-1)\n",
            el ? NS_ConvertUTF16toUTF8(tag).get() : "null", x, y);
    focBefore = mRawFocusBefore;   // the focus move, if any, happened during THAT dispatch
  } else {
    // Breadcrumb BEFORE the synthetic click: page JS run synchronously inside
    // SendMouseEvent dispatch can fault (a native-code MOZ_CRASH like the old
    // DOMClick SubjectPrincipal, or a headless-unimplemented API). If the daemon
    // dies here, this line + the matching core (wherever /proc/sys/kernel/core_pattern
    // points — NOT /media/internal any more, T-057/R8) name the element that
    // triggered it (device U1). Flushed (stderr unbuffered).
    // T-067: the down and the up are logged SEPARATELY. The 2026-07-20 device report could only
    // say "somewhere inside SendMouseEvent" because a single breadcrumb spanned both calls, and
    // down/up run very different code (down: focus/activation/drag-gesture tracking; up: click
    // synthesis + XUL command dispatch out of nsButtonBoxFrame). Which one dies is half the answer.
    fprintf(stderr, "[jihad-bs] mouseSend <%s> at %d,%d n=%d : down\n",
            el ? NS_ConvertUTF16toUTF8(tag).get() : "null", x, y, numClicks);
    // …ToWindow, NOT SendMouseEvent: the plain form dispatches through the widget, and the
    // offscreen PuppetWidget discards it (T-067 — see the block comment above). These go through
    // the presShell instead, which is what makes a tap actually reach the document.
    (void)ret;
    // T-285: a pointer ARRIVES before it presses. The move (no button) is what a page's hover state
    // and mouseover handlers are made of, and a finger gives neither: UXP's own video controls bring
    // their bar back on the pointer's move over the picture (videocontrols.xml onMouseMove), so a tap
    // on a playing video paused it and no bar ever showed (measured 2026-11-08, hidden on all three
    // shells). The raw pen pair has had this hover since T-576; the clickAt path gets it here.
    engine_calls::MouseEventToWindow(u, NS_LITERAL_STRING("mousemove"), (float)x, (float)y, 0, 0, 0, /*buttons*/0);
    engine_calls::MouseEventToWindow(u, down, (float)x, (float)y, 0, numClicks, 0, /*buttons*/1);
    fprintf(stderr, "[jihad-bs] mouseSend : down ok, up\n");
    engine_calls::MouseEventToWindow(u, up,   (float)x, (float)y, 0, numClicks, 0, /*buttons*/0);
    fprintf(stderr, "[jihad-bs] mouseSend done\n");
  }
  // One-shot: off again the moment the dispatch is over, so nothing of ours stays on the page.
  if (probeTarget && probe)
    probeTarget->RemoveEventListener(NS_LITERAL_STRING("click"), probe, true);
  // The single question the fallbacks below are allowed to ask. `defaultPrevented` is reported for
  // the log only — a page that cancels its click has REFUSED the activation, and re-running it by
  // hand is precisely the bug F-2/F-3 record.
  bool clickDelivered = rawClickDelivered || (probe && probe->Saw());
  if (probe && probe->Saw())
    fprintf(stderr, "[jihad-bs] click delivered to the tapped control (defaultPrevented=%d)\n",
            (int)probe->DefaultPrevented());
  // T-067 / R6 keyboard-into-XUL: adopt whatever the ENGINE focused as the keystroke target.
  //
  // A XUL <textbox> (about:config's filter box) is an XBL binding wrapping an ANONYMOUS
  // html:input. `elementFromPoint` never returns anonymous content, so the tap classifier above
  // sees only the XUL <textbox>, decides "not editable", and typing has nowhere to go. Now that
  // the click actually reaches the document it also moves focus for real — and the focus manager
  // DOES resolve through anonymous content — so asking it after the click is what turns a tap on
  // a XUL search field into a working edit target, using the same SetValue/SetSelectionRange
  // machinery HTML fields already use (R2a). Same reason this is not restricted to XUL: any
  // shadow/anonymous text control benefits.
  //
  // Only ADOPTS: it never clears an existing target (the non-editable-tap path above already did
  // that deliberately), and it only follows focus to a real text control.
  //
  // F-7: and only when this tap can be shown to be responsible for that focus — either focus
  // CHANGED across the dispatch, or the focused control is the tapped element itself / anonymous
  // content inside it (a re-tap on the already-focused XUL <textbox>, which must keep working).
  // Adopting whatever happens to be focused fights the tap-away policy twelve lines up: if the
  // page cancels `mousedown` (drag and custom-UI libraries do this routinely) focus never moves,
  // and the old code re-adopted the very field the user just tapped AWAY from — re-raising the VKB
  // over a password field they had dismissed. Neither condition holds for that tap, so it now
  // earns nothing. (focBefore is a bare pointer compared for identity only — never dereferenced.
  // A recycled address can only make this MISS an adoption, which is the safe direction.)
  if (!mChrome->mFocusedEditable) {
    nsCOMPtr<nsIFocusManager> fm = do_GetService("@mozilla.org/focus-manager;1");
    if (fm) {
      nsCOMPtr<nsIDOMElement> foc; fm->GetFocusedElement(getter_AddRefs(foc));
      bool causedByThisTap = (foc.get() != focBefore) || jihadIsSelfOrInside(foc, effEl) ||
                             jihadIsInsideFrameOf(foc, effEl);
      foc = edHostControl(foc);   // after the identity test, which is on the raw focus
      if (causedByThisTap && edIsTextInput(foc)) {
        mChrome->mFocusedEditable = foc;
        mEditorFocused = true; mEditorFieldType = 0; mEditorFocusDirty = true;
        fprintf(stderr, "[jihad-bs] adopted engine-focused text control as the edit target\n");
      }
    }
  }
  // A tap on a FRAME whose focused control is already the edit target: the keyboard was hidden by
  // its own key, the engine's focus stayed on the field, and the user taps the field again. The
  // classifier above saw an <iframe> and said "not editable", and the adoption above has nothing
  // to adopt (the target is set). By finger 2026-10-25 (jihad-frame-field.html) the keyboard
  // stayed down. It comes back as it would for a tap on the control itself.
  if (!mEditorFocused && mChrome->mFocusedEditable &&
      jihadIsInsideFrameOf(mChrome->mFocusedEditable, effEl)) {
    nsCOMPtr<nsIFocusManager> fm2 = do_GetService("@mozilla.org/focus-manager;1");
    nsCOMPtr<nsIDOMElement> foc2; if (fm2) fm2->GetFocusedElement(getter_AddRefs(foc2));
    foc2 = edHostControl(foc2);
    if (foc2 && foc2 == mChrome->mFocusedEditable && edIsTextInput(foc2)) {
      mEditorFocused = true; mEditorFieldType = 0; mEditorFocusDirty = true;
      fprintf(stderr, "[jihad-bs] a tap on the frame of the edit target: the keyboard again\n");
    }
  }
  // F-001/F-004 + T-067 + F-2: only now do we know whether a click reached the control. If one
  // did, we do nothing at all — the engine ran the default action (or the page cancelled it, which
  // is equally its decision), fired `input`/`change` itself, in the right order, with the right
  // trust flags. Only a click that NEVER ARRIVED licenses the hand-flip.
  nsCOMPtr<nsIDOMHTMLInputElement> toggledCtrl; bool toggledState = false;
  if (pendingToggle && clickDelivered) {
    bool nowChecked = false; pendingToggle->GetChecked(&nowChecked);
    fprintf(stderr, "[jihad-bs] control click delivered — engine owns the toggle (checked=%d)\n",
            (int)nowChecked);
  } else if (pendingToggle) {
    bool wanted = toggleIsRadio ? true : !toggleWasChecked;
    if (wanted != toggleWasChecked) {
      fprintf(stderr, "[jihad-bs] NO click reached the control — hand-flipping (F-2 fallback)\n");
      pendingToggle->SetChecked(wanted);
      bool ind = false; pendingToggle->GetIndeterminate(&ind);
      if (ind) pendingToggle->SetIndeterminate(false);            // F-007
      toggledCtrl = pendingToggle; toggledState = wanted;
    }
  }
  if (toggledCtrl) {
    nsCOMPtr<nsIDOMNode> cn = do_QueryInterface(toggledCtrl);
    nsCOMPtr<nsIDOMDocument> cdoc; if (cn) cn->GetOwnerDocument(getter_AddRefs(cdoc));
    nsCOMPtr<nsIDOMEventTarget> ct = do_QueryInterface(toggledCtrl);
    if (cdoc && ct) {
      nsCOMPtr<nsIDOMEvent> iev; cdoc->CreateEvent(NS_LITERAL_STRING("Event"), getter_AddRefs(iev));
      if (iev) { iev->InitEvent(NS_LITERAL_STRING("input"),  true, false); bool d = false; ct->DispatchEvent(iev, &d); }
      nsCOMPtr<nsIDOMEvent> cev; cdoc->CreateEvent(NS_LITERAL_STRING("Event"), getter_AddRefs(cev));
      if (cev) { cev->InitEvent(NS_LITERAL_STRING("change"), true, false); bool d = false; ct->DispatchEvent(cev, &d); }
    }
    fprintf(stderr, "[jihad-bs] toggled control -> %d\n", toggledState);
  }
  // A tapped SUBMIT control (search "Go" button, login submit). This used to be UNCONDITIONAL,
  // because the click's submit default action never ran offscreen. Now it does (T-067), so an
  // unconditional FireFormSubmit here would submit the form TWICE — two loads racing, and on a
  // POST form a genuinely duplicated request. So it is now a FALLBACK, taken only if nothing
  // actually started loading.
  //
  // The docshell's own busy flags are the check, not `mLinkClicked`: mLinkClicked is set from the
  // progress listener, and a submit begun inside the click dispatch has not necessarily reported
  // STATE_START by the time this line runs, whereas the docshell is marked busy synchronously
  // when the load is initiated. Both are consulted, so either signal suppresses the fallback.
  // (That interlock's TIMING was re-verified in review — OnLinkClickSync sets mBusyFlags
  // synchronously inside the mouseup dispatch — and is deliberately left alone.)
  //
  // F-3: busy flags alone were never enough, because "nothing started loading" also describes
  // every LEGITIMATE refusal — an `onsubmit` that returns false (the handler then ran twice per
  // tap), a preventDefault()ed submit click (which still navigated), and a DISABLED button (which
  // submitted, because the classifier read the `type` attribute and never asked GetDisabled the
  // way the checkbox branch does). So the fallback now requires, in addition: no click was
  // delivered to the control at all, and the control is not disabled.
  uint32_t busy = nsIDocShell::BUSY_FLAGS_NONE;
  { nsCOMPtr<nsIDocShell> bds = GetDocShell(mChrome->mBrowser);
    if (bds) bds->GetBusyFlags(&busy); }
  bool navStarted = (busy != nsIDocShell::BUSY_FLAGS_NONE) ||
                    (mChrome->mLinkClicked && mChrome->mLinkClicked != navBefore);
  if (navStarted) {
    fprintf(stderr, "[jihad-bs] click started a load (busy=0x%x) — no fallback submit\n",
            (unsigned)busy);
  }
  {
    // Classify first, gate after, so the "declined" diagnostic below is only printed for a tap
    // that really was on a submit control — the whole point of F-3 is telling a refusal apart
    // from a dropped event, and a log line on every ordinary tap would bury it.
    nsCOMPtr<nsIDOMHTMLFormElement> sform;
    { nsAutoString tg2; if (effEl) effEl->GetTagName(tg2);
      std::string t2 = NS_ConvertUTF16toUTF8(tg2).get();
      for (char& c : t2) c = (char)toupper((unsigned char)c);
      if (t2 == "BUTTON") {
        nsCOMPtr<nsIDOMHTMLButtonElement> btn = do_QueryInterface(effEl);
        nsAutoString bt; if (effEl) effEl->GetAttribute(NS_LITERAL_STRING("type"), bt);
        std::string bts = NS_ConvertUTF16toUTF8(bt).get();
        for (char& c : bts) c = (char)tolower((unsigned char)c);
        // GetDisabled, not the attribute: it also catches a button inside a <fieldset disabled>
        // (F-3, mirroring the checkbox branch's F-007 check). A disabled control receives no
        // click, so without this the "no click arrived" test would read as a dropped event.
        bool bdis = false; if (btn) btn->GetDisabled(&bdis);
        if (btn && !bdis && (bts.empty() || bts == "submit")) btn->GetForm(getter_AddRefs(sform));   // default type is submit
      } else if (t2 == "INPUT") {
        nsAutoString it; if (effEl) effEl->GetAttribute(NS_LITERAL_STRING("type"), it);
        std::string its = NS_ConvertUTF16toUTF8(it).get();
        for (char& c : its) c = (char)tolower((unsigned char)c);
        if (its == "submit" || its == "image") {
          nsCOMPtr<nsIDOMHTMLInputElement> ib = do_QueryInterface(effEl);
          bool idis = false; if (ib) ib->GetDisabled(&idis);          // F-3, as above
          if (ib && !idis) ib->GetForm(getter_AddRefs(sform));
        }
        // (checkbox/radio are flipped BEFORE the click above — F-001 — not here.)
      }
    }
    if (sform && clickDelivered) {
      fprintf(stderr, "[jihad-bs] submit control got its click and the form did not submit — the "
                      "page's decision (onsubmit/preventDefault), not a dropped event (F-3)\n");
    } else if (sform && !navStarted) {
      fprintf(stderr, "[jihad-bs] NO click reached the submit control — falling back (F-3)\n");
      FireFormSubmit(sform);
    }
    // XUL needs NOTHING here (T-067/R6). The 2026-07-20 note that used to sit at this line said
    // XUL `oncommand` activation had to be hand-fired and that doing so crashed the daemon. Both
    // halves were consequences of the dropped-event defect: with the events actually reaching the
    // document, `nsButtonBoxFrame` synthesises the `command` itself off the real click, exactly as
    // it does in a normal browser. Measured on the headless build: a tap on about:config's
    // "I promise to be careful!" reaches `oncommand@about:config` -> `ShowPrefs@config.js:346`
    // and the prefs tree replaces the warning deck (xul_test phase D, default click coordinate).
    // No synthetic command event, and no crash ON DESKTOP — the device has not run this path since
    // the change, and the XUL frame code it now reaches there (holdAt -> contextmenu -> menupopup,
    // tree frames) is more than has ever run on a widget probe that reports theme components
    // ABSENT. Treat "no crash" as a desktop result until a device session says otherwise (F-4).
    // Did this tap land on a control that OPENS a menu (the about:addons tools button is
    // <toolbarbutton type="menu">)? Remember it, so the duplicate delivery of this same
    // physical tap can be dropped instead of toggling the menu straight back shut — the
    // "opens for a second, then dismisses itself" seen on device.
    //
    // Keyed on the ANCHOR, not on the popup being open: XUL opens menus ASYNCHRONOUSLY
    // (nsXULPopupManager::ShowMenu async=1), so asking "is a popup open?" at the end of
    // this function still answers no, and the guard would never arm. Measured — that is
    // exactly why the first attempt at this did nothing.
    if (effEl) {
      nsAutoString tgm; effEl->GetTagName(tgm);
      std::string t = NS_ConvertUTF16toUTF8(tgm).get();
      for (char& c : t) c = (char)toupper((unsigned char)c);
      nsAutoString typeAttr; effEl->GetAttribute(NS_LITERAL_STRING("type"), typeAttr);
      std::string ty = NS_ConvertUTF16toUTF8(typeAttr).get();
      for (char& c : ty) c = (char)tolower((unsigned char)c);
      const bool opensMenu = (t == "MENU" || t == "MENULIST" || t == "MENUBUTTON" ||
                              ((t == "TOOLBARBUTTON" || t == "BUTTON") &&
                               (ty == "menu" || ty == "menu-button")));
      if (opensMenu) {
        mPopupOpenMs = jihadInputNowMs();
        mPopupOpenX = x; mPopupOpenY = y;
        fprintf(stderr, "[jihad-bs] clickAt (%d,%d) hit a menu anchor <%s type=%s> — "
                        "duplicate taps suppressed for 700 ms\n", x, y, t.c_str(), ty.c_str());
      }
    }
  }
}

bool GoannaRenderPage::TakeEditorFocus(bool* focused, int* fieldType, int* fieldActions) {
  if (!mEditorFocusDirty) return false;
  mEditorFocusDirty = false;
  if (!mEditorFocused) NotifyChrome("jihad-formfill-close", "keyboard");   // the keyboard goes down: so do the offered values
  if (focused) *focused = mEditorFocused;
  if (fieldType) *fieldType = mEditorFieldType;
  if (fieldActions) *fieldActions = 0;
  return true;
}

bool GoannaRenderPage::ClearEditorFocus() {
  bool was = mEditorFocused;
  mEditorFocused = false;
  mEditorFocusDirty = false;   // any pending change is superseded by the navigation
  if (mChrome) {
    mChrome->mFocusedEditable = nullptr;   // the field is no longer the type target
    mChrome->mHeldEditable = nullptr;      // nor is the one a hold was on (T-691)
    mChrome->mEngineFocusEvent = false;    // pending engine focus/blur belongs to the old page
    mChrome->mEngineFocusIsText = false;
  }
  return was;
}

// T-584: WHERE THE PAGE PAINTED. The plugin lane (BrowserPageGoanna::pluginLaneFrame) learns of a change of the page's
// by the compositor's count of requests, which says that something asked for a composite and not where: a first tap
// on a movie, and the whole frame of the lane's own beat, each moved the count for the movie's own rect alone, the lane
// shut for "a change of the page's" and the movie's pictures went the compositor's slower way for 100 to 500 ms (a
// picture 93 to 394 ms late: late.sh and firstpic.sh, 2026-11-30). The engine says where it painted in its
// MozAfterPaint event, which goes to the window's root alone (chrome listeners; a page's script gets none, and this
// embedding's docshell has no chrome event handler of its own to listen on). jihadPageCommands.js listens there
// (it reaches the root as chrome script does) and keeps the rects; the lane asks through it, a string answered in
// place as Find's step is. On; JIHAD_PAINT_RECTS=0 is the lane as it was (a composite asked shuts it), for an A/B run.
// With it (probe10, 2026-11-30): the first key's picture 89 to 125 ms after its tap in the three shells where
// Mochi's had taken 265 to 394.
static bool jihadPaintRectsOn() {
  static const bool on = !getenv("JIHAD_PAINT_RECTS") || atoi(getenv("JIHAD_PAINT_RECTS")) != 0;
  return on;
}
bool GoannaRenderPage::PaintRectsOn() const { return jihadPaintRectsOn() && mChrome && mChrome->mPaintWatching; }
// What was painted since the last asking, against a rect of the viewport (CSS pixels): 0 nothing, 1 inside the rect
// only (a pixel's slack), 2 something outside it, in a frame's document, or more than is kept; and the component
// forgets what it answered for. The first asking of a window begins the watch and answers 2.
int GoannaRenderPage::PaintedOutside(int l, int t, int r, int b, bool say) {
  if (!jihadPaintRectsOn() || !mChrome || !mChrome->mBrowser) return 2;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  nsCOMPtr<nsISupportsString> q = do_CreateInstance("@mozilla.org/supports-string;1");
  if (!u || !obs || !q) return 2;
  uint64_t id = 0;
  if (NS_FAILED(u->GetOuterWindowID(&id))) return 2;
  char buf[96];
  snprintf(buf, sizeof buf, "%llu %d %d %d %d", (unsigned long long)id, l, t, r, b);
  nsAutoString d; d.AssignASCII(buf);
  q->SetData(d);
  obs->NotifyObservers(q, "jihad-paint-ask", nullptr);
  mChrome->mPaintAsked = true;
  nsAutoString a; q->GetData(a);
  // "P0|P1|P2 <events> <rects> <one outside, or ->": anything else is no answer (no component: the question comes back
  // as it was asked; or the watch just begun). The "P" is what tells an answer from a question (the review, F-3).
  NS_ConvertUTF16toUTF8 a8(a);
  const char* s = a8.get();
  if (!(s[0] == 'P' && s[1] >= '0' && s[1] <= '2' && s[2] == ' ')) return 2;
  if (!mChrome->mPaintWatching) { mChrome->mPaintWatching = true; fprintf(stderr, "[jihad-bs] paint rects: the engine's paints are watched\n"); }
  if (say && s[1] != '0') fprintf(stderr, "[jihad-bs] paint rects: %s the plugin's %d,%d-%d,%d: %s\n", s[1] == '1' ? "all inside" : "not all inside", l, t, r, b, s + 3);
  return s[1] - '0';
}
// The watch ended (a page with no movie): the component takes its listener off the window's root, so a page with no
// movie pays nothing for it (the engine keeps every paint's invalidation for a listener; the review, F-6).
void GoannaRenderPage::PaintWatchOff() {
  if (!mChrome || !mChrome->mPaintAsked || !mChrome->mBrowser) return;
  mChrome->mPaintWatching = false; mChrome->mPaintAsked = false;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  nsCOMPtr<nsISupportsString> q = do_CreateInstance("@mozilla.org/supports-string;1");
  uint64_t id = 0;
  if (!u || !obs || !q || NS_FAILED(u->GetOuterWindowID(&id))) return;
  char buf[48];
  snprintf(buf, sizeof buf, "off %llu", (unsigned long long)id);
  nsAutoString d; d.AssignASCII(buf);
  q->SetData(d);
  obs->NotifyObservers(q, "jihad-paint-ask", nullptr);
  fprintf(stderr, "[jihad-bs] paint rects: the watch ended (no movie on the page)\n");
}

// (Re)register the capture-phase focus/blur pair on the CURRENT top document (Atlas IM-context
// port: the engine, not the tap heuristic, is the authority on editor focus). Called after each
// completed load; a same-document (SPA) completion re-resolves to the same target and no-ops.
// Listening on the document — not the window — survives everything but a doc swap, which is
// exactly when we re-register. Safe to call from the guarded pump only (resolves layout).
void GoannaRenderPage::RegisterEngineFocusListener() {
  if (!mChrome) return;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return;
  nsCOMPtr<nsIContentViewer> cv; ds->GetContentViewer(getter_AddRefs(cv));
  if (!cv) return;
  nsCOMPtr<nsIDOMDocument> doc; cv->GetDOMDocument(getter_AddRefs(doc));
  if (!doc) return;
  nsCOMPtr<nsIDOMEventTarget> tgt = do_QueryInterface(doc);
  if (!tgt || tgt == mChrome->mFocusListenTarget) return;   // same doc: already registered
  static const char* const kThemeEvents[] = {"InstallBrowserTheme", "PreviewBrowserTheme", "ResetBrowserThemePreview"};
  if (mChrome->mFocusListenTarget) {
    mChrome->mFocusListenTarget->RemoveEventListener(NS_LITERAL_STRING("focus"), mChrome, true);
    mChrome->mFocusListenTarget->RemoveEventListener(NS_LITERAL_STRING("blur"), mChrome, true);
    for (const char* ev : kThemeEvents)
      mChrome->mFocusListenTarget->RemoveEventListener(NS_ConvertASCIItoUTF16(ev), mChrome, true);
  }
  tgt->AddEventListener(NS_LITERAL_STRING("focus"), mChrome, true);
  tgt->AddEventListener(NS_LITERAL_STRING("blur"), mChrome, true);
  // The theme sites' events bubble from the element to the document; a capture listener on
  // the document sees them (unlike DOMTitleChanged, which goes to chrome only).
  for (const char* ev : kThemeEvents) tgt->AddEventListener(NS_ConvertASCIItoUTF16(ev), mChrome, true);
  mChrome->mFocusListenTarget = tgt;
}

// Merge engine-observed focus/blur into the VKB state machine (drained by TakeEditorFocus).
// Emits only on CHANGE — the tap path keeps its always-re-raise semantics (the user may have
// manually dismissed the VKB), engine events don't need them. The Atlas autofocus gate drops a
// RAISE that arrives before any tap on this page (a load-time autofocus grabbing the keyboard
// would block the app's own address bar); lowers always pass — they can only unwedge (T4).
void GoannaRenderPage::PollEngineFocus() {
  if (!mChrome || !mChrome->mEngineFocusEvent) return;
  mChrome->mEngineFocusEvent = false;
  bool text = mChrome->mEngineFocusIsText;
  if (text && !mChrome->mUserInteracted) return;   // autofocus before first tap: don't raise
  if (text != mEditorFocused) {
    mEditorFocused = text;
    mEditorFieldType = 0;
    mEditorFocusDirty = true;
  }
}

// Drain the same-document location flag (fragment change / pushState / replaceState). One shot:
// the caller re-reports the url, and a second report for the same change would be noise.
bool GoannaRenderPage::TakeSameDocumentLocation() {
  if (!mChrome || !mChrome->mSameDocLocation) return false;
  mChrome->mSameDocLocation = false;
  return true;
}

bool GoannaRenderPage::FocusedEditableBox(int* top, int* bottom) {
  if (!mChrome || !mChrome->mFocusedEditable) return false;
  nsCOMPtr<nsIDOMClientRect> r;
  mChrome->mFocusedEditable->GetBoundingClientRect(getter_AddRefs(r));
  if (!r) return false;
  float t = 0, b = 0;
  r->GetTop(&t); r->GetBottom(&b);
  if (top) *top = (int)t - (t < 0 ? 1 : 0);
  if (bottom) *bottom = (int)(b + 0.999f);
  return true;
}

bool GoannaRenderPage::TakeNewWindowUrl(std::string* url) {
  // T-576: a movie's tapped link to a new window (a game's sponsor) goes the same way as window.open's address
  if (mChrome && mChrome->mNewWindowUrl.IsEmpty() && jihad_plugin_take_new_window && mChrome->mBrowser) {
    nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
    char buf[2048];
    if (ds && jihad_plugin_take_new_window(ds, buf, sizeof buf)) mChrome->mNewWindowUrl.Assign(buf);
  }
  if (!mChrome || mChrome->mNewWindowUrl.IsEmpty()) return false;
  if (url) *url = mChrome->mNewWindowUrl.get();
  mChrome->mNewWindowUrl.Truncate();
  return true;
}

bool GoannaRenderPage::TakeClickNav(std::string* url, std::string* referrer, uint32_t* policy) {
  if (mClickNavUrl.empty()) return false;
  if (url) *url = mClickNavUrl;
  if (referrer) *referrer = mClickNavReferrer;
  if (policy) *policy = mClickNavPolicy;
  if (mChrome) { mChrome->mNextTrigger = mChrome->mClickTrigger; mChrome->mNextIsHistory = false; }
  mClickNavUrl.clear(); mClickNavReferrer.clear(); mClickNavPolicy = 0;
  return true;
}

// webOS raw key -> what the DOM calls it (T-109's "mapping any GRE handover has to build first").
// The three fields used to be forwarded raw, and none is in the namespace SendKeyEvent expects:
//   * arrows arrive as 0xE0A0-0xE0A3; DOM VK_LEFT is 37. Measured on the device 2026-10-01: a
//     document keydown listener saw `keyCode 57507` for Right. Nothing that matches on a VK_*
//     value — a page's own handler, the engine's arrow-key scrolling, a XUL <key>, a tree — could
//     ever match a key this platform sends.
//   * the VKB (and a Bluetooth keyboard) put a printable character in `key` with chr == 0, so the
//     keypress carried charCode 0 and a lower-case letter's keydown carried its ASCII value,
//     which is a DIFFERENT key in DOM terms ('a' = 97 = VK_NUMPAD1).
//   * the modifier mask is npPalm's (Ctrl 1, Alt 2, Shift 4, Meta 8); the DOM's has Alt 1, Ctrl 2.
// The codes are the ones a keyboard was MEASURED to send (see BrowserPageGoanna::keyDown): the
// Up/Down pair in particular was the other way round here until that measurement.
// This path runs only when NO text field is the edit target — typing is keyDown/InsertText.
static void jihadMapKey(int raw, int chr, int* domKey, int* domChar) {
  *domKey = 0; *domChar = 0;
  switch (raw) {
    case 0xE0A0: *domKey = 38; return;   // Up     (measured from a kernel keyboard, 2026-10-01)
    case 0xE0A1: *domKey = 40; return;   // Down
    case 0xE0B1: *domKey = 36; return;   // Home
    case 0xE0B2: *domKey = 35; return;   // End
    case 0xE0A2: *domKey = 37; return;   // Left
    case 0xE0A3: *domKey = 39; return;   // Right
    case 0xE0B3: *domKey = 33; return;   // PageUp
    case 0xE0B4: *domKey = 34; return;   // PageDown
    case 127:    *domKey = 46; return;   // forward Delete
    case 8: case 9: case 13: case 27: *domKey = raw; return;   // same value in both namespaces
    case 0x80:   *domKey = 16; return;   // Shift
    case 0x81: case 0x83: *domKey = 18; return;   // Alt / Option
    case 0x82:   *domKey = 17; return;   // Ctrl
    default: break;
  }
  unsigned c = (chr >= 0x20 && chr != 0x7f) ? (unsigned)chr
             : (raw >= 0x20 && raw != 0x7f) ? (unsigned)raw : 0u;
  if (c >= 0xE000 && c <= 0xF8FF) c = 0u;        // an unmapped special key, not text
  if (c >= 0xD800 && c <= 0xDFFF) c = 0u;
  if (!c) return;
  *domChar = (int)c;
  if (c >= 'a' && c <= 'z') *domKey = (int)c - 32;
  else if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == ' ') *domKey = (int)c;
}

bool GoannaRenderPage::KeyEvent(const char* type, int keyCode, int charCode, int modifiers,
                                bool evenIfEditing) {
  if (!mChrome) return false;
  // When the user is typing into a field we tracked via ClickAt (mFocusedEditable), DO NOT
  // dispatch a synthesized key event through the engine. SendKeyEvent routes to the focused
  // editor, and a headless PuppetWidget has no backing widget for the editor's key/caret
  // handling -> SIGSEGV (the same class of crash as Focus()). Text entry for these fields is
  // handled by InsertText (a plain DOM value mutation) via insertStringAtCursor instead.
  //
  // T-109 (2026-08-10, SOURCE READ ONLY, no device): this is the SECOND gate on that condition —
  // BrowserPageGoanna::keyDown has its own. Deleting only the caller's branch to "hand the key path
  // back to platformHTMLBindings.xml" makes the field DEAD rather than GRE-driven, because keyDown
  // then falls through to here and this returns without dispatching anything. Both must go, together,
  // and only after the device pass recorded on cavekit-gre-widgets.md R3.
  // The SIGSEGV named above is the mTabChild null-deref in PuppetWidget::DispatchEvent, and it IS on
  // this exact path (nsContentUtils::SendKeyEvent sets mIsSynthesizedForTests because we pass
  // aAdditionalFlags == 0), and patch 0005 already guards it — so the stated reason is PROBABLY
  // obsolete. It has never been re-tested, and "probably" does not justify removing a guard on the
  // most-used path in the browser. NB the "patch 0010" above is stale numbering: it is 0005.
  // RE-TESTED 2026-10-01 on the device (webOS CE 3.1.0) with JIHAD_GRE_KEYS, which passes
  // `evenIfEditing`: typing, arrows, Home/End, Backspace and Delete reached the focused editor and
  // nothing crashed. The guard's reason IS obsolete; it stays because the daemon's own editing is
  // still the shipping path, and two paths editing one field is worse than either (the kit has
  // the measurements).
  if (mChrome->mFocusedEditable && !evenIfEditing)
    return false;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return false;
  bool ret = false;
  NS_ConvertUTF8toUTF16 t(type);
  // There is no sendKeyEventToWindow, so this goes through the widget — which used to mean it
  // was swallowed, because PuppetWidget::GetCurrentWidgetListener consulted only the ATTACHED
  // listener and nothing attaches in this embedding. That is fixed in the engine now (patch
  // 0005, mirroring nsWindow's `mAttachedWidgetListener ? … : mWidgetListener`), so synthesized
  // key events reach the DOM: verified 2026-08-04, a document keydown/keyup listener sees them.
  // T-109 (2026-08-10, SOURCE READ ONLY) recorded that all three fields were forwarded RAW; as of
  // 2026-10-01 they are mapped first (jihadMapKey above). The bullets are kept as the reason why.
  //  * keyCode is NpPalmKeyEvent::rawkeyCode, so the webOS arrows arrive as 0xE0A0-0xE0A3 while DOM
  //    VK_LEFT is 37. nsXBLPrototypeHandler::KeyEventMatched compares against the VK_* value, so NO
  //    keycode handler in platformHTMLBindings.xml can ever match a key this VKB sends.
  //  * for a keypress, nsContentUtils::SendKeyEvent sets mCharCode = charCode and zeroes mKeyCode
  //    when charCode is non-zero. The VKB puts the printable character in `key` with chr == 0, so a
  //    keypress lands with mCharCode 0, IsInputtingText() is false, and the editor inserts nothing.
  //  * modifiers is the npPalm mask (Ctrl 1, Alt 2, Shift 4, Meta 8) against MODIFIER_ALT 1 /
  //    CONTROL 2 / SHIFT 4 / META 8: Shift and Meta agree by coincidence, Ctrl and Alt are SWAPPED.
  //    Unobservable today only because the VKB emits neither Ctrl nor Alt; a Bluetooth keyboard
  //    would expose it. Left as-is on purpose — no device here to verify a live-path change.
  int domKey = 0, domChar = 0;
  jihadMapKey(keyCode, charCode, &domKey, &domChar);
  int mods = (modifiers & ~3) | ((modifiers & 1) << 1) | ((modifiers & 2) >> 1);   // Ctrl <-> Alt
  // A keypress carries the character (and then no keyCode); keydown/keyup carry the key.
  // T-575: a keydown has no character in the DOM, but a player's key event does, as in the stock host (and
  // AS's charCode comes from it: 'a' read 65, not 97). And webOS's own special keys stay its own: the player
  // takes a raw code under 0x100 for text, so the DOM's 38 for Up read as '&', AS's 55. The next event's.
  // T-658: Shift too goes to the player as webOS's raw code (0x80), which its key handler knows as the modifier
  // (libflashplayer.so 0x44a14): ActionScript reads keyCode 16 and a field takes nothing; as the DOM's 16 it was a
  // character and a field showed a control glyph at each press (seen 2026-11-16). Ctrl stays the DOM's 17: the
  // player's own reading of webOS's 0x82 gave ActionScript keyCode -1 and emptied the focused field (measured the
  // same day), and a game's Ctrl (17, a common fire key) is worth more than a glyph in a field.
  if (jihad_plugin_key_char) jihad_plugin_key_char(domChar, (keyCode >= 0xE000 || keyCode == 0x80) ? keyCode : 0);
  if (strcmp(type, "keypress") == 0) engine_calls::KeyEvent(u, t, domChar ? 0 : domKey, domChar, mods, &ret);
  // the character goes with a keydown and a keyup too: it names the key (KeyboardEvent.key, engine patch 0138; the
  // engine keeps mCharCode 0 for them all the same)
  else                               engine_calls::KeyEvent(u, t, domKey, domChar, mods, &ret);
  if (jihad_plugin_key_char) jihad_plugin_key_char(0, 0);
  return ret;   // the default action was taken (nobody cancelled it)
}

bool GoannaRenderPage::TouchEvent(const char* type, int x, int y) {
  return TouchEvent(type, &x, &y, 1);
}

bool GoannaRenderPage::TouchEvent(const char* type, const int* px, const int* py, int count) {
  if (!mChrome || !px || !py || count <= 0) return false;
  // A touch that begins on the offered form values (FormFillTap) is kept from the page to its end, and is not
  // "consumed": the pen events and the tap that follow are what act on the list.
  if (strcmp(type, "touchstart") == 0 && count == 1) {
    mFormFillTouch = FormFillTap(px[0], py[0], false) != 0;
    if (mFormFillTouch) { mFormFillPressMs = jihadInputNowMs(); mFormFillPressX = px[0]; mFormFillPressY = py[0]; }
  }
  if (mFormFillTouch) {
    if (strcmp(type, "touchend") == 0 && count <= 1) mFormFillTouch = false;
    return false;
  }
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return false;
  // One identifier per contact, stable across the start/move/end of a gesture — that is what
  // makes a two-finger pinch expressible: the page tracks each Touch by identifier and reads
  // the CHANGE in their separation. Sending N points with one shared id would look like a
  // single finger teleporting.
  const int kMax = 10;
  if (count > kMax) count = kMax;
  uint32_t ids[kMax]; int32_t xs[kMax], ys[kMax];
  uint32_t rxs[kMax], rys[kMax]; float angs[kMax], forces[kMax];
  for (int i = 0; i < count; ++i) {
    ids[i] = (uint32_t)i; xs[i] = px[i]; ys[i] = py[i];
    rxs[i] = 1; rys[i] = 1; angs[i] = 0.0f; forces[i] = 1.0f;
  }
  // `ret` is sendTouchEventToWindow's aPreventDefault out-param: true when a content listener
  // called preventDefault on the event. Gecko dispatches one DOM event per CHANGED touch and
  // this out-param reports the whole dispatch, so a two-finger touchstart answers once for both.
  // It used to be discarded; it is the input to the mouse suppressor.
  bool ret = false;
  NS_ConvertUTF8toUTF16 t(type);
  nsresult rv = engine_calls::TouchEventToWindow(u, t, ids, xs, ys, rxs, rys, angs, forces, count, 0, &ret);
  // A failed dispatch is not a consumed gesture. Reporting "consumed" on failure would suppress
  // the pen events too, and the tap would do nothing at all.
  if (NS_FAILED(rv)) return false;
  return ret;
}

void GoannaRenderPage::SetJavaScriptEnabled(bool enabled) {
  // The card's value is the DEFAULT, exactly as for the three settings above
  // (CardDefaultsBranch): a value the user set on about:preferences is a user pref and wins.
  // This used to write the user branch, and the card sends it on every connect, so a
  // JavaScript switch on the settings page was undone by the next card launch — measured
  // 2026-10-01: the page wrote false, a page loaded afterwards ran no script, the card was
  // relaunched (`setEnableJavaScript 1`) and script was back on. That, not the docShell, is why
  // the page could not carry the row.
  nsCOMPtr<nsIPrefBranch> def = CardDefaultsBranch();
  if (def) def->SetBoolPref("javascript.enabled", enabled);
  SyncScriptGate();
}

// Script is gated twice: by the pref, read when a page's global is created, and by the
// docShell's own flag, which acts on the page already loaded. Keep the flag equal to the
// EFFECTIVE pref so the two never disagree — called when the card sends its value and at the
// start of every load the daemon issues, which is how a change made on about:preferences
// (a pref write this code never sees) reaches the docShell. Chrome pages are immune to both.
void GoannaRenderPage::SyncScriptGate() {
  if (!mChrome) return;
  nsCOMPtr<nsIPrefBranch> pb = do_GetService("@mozilla.org/preferences-service;1");
  bool on = true;
  if (!pb || NS_FAILED(pb->GetBoolPref("javascript.enabled", &on))) return;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  bool cur = true;
  if (ds && NS_SUCCEEDED(ds->GetAllowJavascript(&cur)) && cur != on) ds->SetAllowJavascript(on);
}

// JSON string escape for the HitTest reply (quotes, backslash, control chars). The values
// are page-controlled (href/alt/text), so this is load-bearing, not cosmetic.
static void jihadJsonEscape(const nsAString& in, std::string* out, size_t maxLen) {
  NS_ConvertUTF16toUTF8 u8(in);
  const char* s = u8.get();
  size_t n = strlen(s);
  if (n > maxLen) {
    n = maxLen;
    // never cut a UTF-8 sequence in half — pbnjson would reject the whole document
    while (n > 0 && ((unsigned char)s[n] & 0xC0) == 0x80) --n;
  }
  for (size_t i = 0; i < n; ++i) {
    unsigned char c = (unsigned char)s[i];
    switch (c) {
      case '"':  out->append("\\\""); break;
      case '\\': out->append("\\\\"); break;
      default:
        if (c < 0x20) { char b[8]; snprintf(b, sizeof b, "\\u%04x", c); out->append(b); }
        else out->push_back((char)c);
    }
  }
}

// Does the page listen for contextmenu anywhere a hold on this element would reach: the element, its ancestors, the
// document, the window? Such a page may have a menu of its own for it (preventDefault), which only the event tells.
static bool jihadPageListensForHold(nsIDOMElement* el) {
  // by the engine's listener service (XPCOM: this program reaches no internal symbol of the engine's library)
  nsCOMPtr<nsIEventListenerService> els = do_GetService("@mozilla.org/eventlistenerservice;1");
  if (!els || !el) return false;
  const nsString type = NS_LITERAL_STRING("contextmenu");
  nsCOMPtr<nsIDOMNode> node = do_QueryInterface(el);
  for (int depth = 0; node && depth < 512; ++depth) {       // the document is the root element's parent
    nsCOMPtr<nsIDOMEventTarget> t = do_QueryInterface(node);
    bool has = false;
    if (t && NS_SUCCEEDED(els->HasListenersFor(t, type, &has)) && has) return true;
    nsCOMPtr<nsIDOMNode> p; node->GetParentNode(getter_AddRefs(p)); node = p;
  }
  nsCOMPtr<nsIDOMDocument> doc;
  el->GetOwnerDocument(getter_AddRefs(doc));
  nsCOMPtr<mozIDOMWindowProxy> w;
  if (doc) doc->GetDefaultView(getter_AddRefs(w));
  nsCOMPtr<nsIDOMEventTarget> wt = do_QueryInterface(w);
  bool has = false;
  return wt && NS_SUCCEEDED(els->HasListenersFor(wt, type, &has)) && has;
}

static already_AddRefed<nsIDOMElement> jihadDeepElementAt(nsIDOMWindowUtils* top, float x, float y);   // below

void GoannaRenderPage::HitTestAt(int x, int y, std::string* json, bool* withheld) {
  if (withheld) *withheld = false;
  char head[96];
  snprintf(head, sizeof head, "{\"isNull\":true,\"x\":%d,\"y\":%d}", x, y);
  *json = head;                                  // the safe default: nothing at the point
  if (!mChrome || !mChrome->mBrowser) return;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return;
  nsCOMPtr<nsIDOMElement> el = engine_calls::ElementAt(u, (float)x, (float)y);
  if (!el) return;
  nsAutoString tag; el->GetTagName(tag);
  // Nearest <a href> / <img> ancestors — the press usually lands on inline content inside
  // them (same walk as clickAt; depth cap is a cycle guard).
  // The link and the image are looked for from the element the daemon's own image commands find (jihadImageNodeAt):
  // a frame at the point entered, and an image by its loading content, which an <img> (with a src or with a srcset
  // alone), an <input type=image> and an SVG <image> share and which knows the source shown. Until 2026-11-30 this
  // walk began at the top document's element and knew an <img> by its src attribute only: a hold on a framed image,
  // an SVG <image>, an image button or a srcset-only <img> raised no image menu in any interface, while the daemon's
  // commands would have answered for each (the verifier, cavekit-image-menu.md R1's fourth criterion).
  nsAutoString href, linkText, imgSrc, imgAlt;
  nsCOMPtr<nsIDOMElement> deep = jihadDeepElementAt(u, (float)x, (float)y);
  if (!deep) deep = el;
  nsCOMPtr<nsIDOMNode> node = do_QueryInterface(deep);
  bool imgLooked = false;
  for (int depth = 0; node && depth < 256; ++depth) {
    if (href.IsEmpty()) {
      nsCOMPtr<nsIDOMHTMLAnchorElement> a = do_QueryInterface(node);
      if (a) { a->GetHref(href); node->GetTextContent(linkText); }
    }
    if (imgSrc.IsEmpty() && depth < 3) {   // the element or one of its two nearest ancestors, as jihadImageNodeAt
      nsCOMPtr<nsIImageLoadingContent> ilc = do_QueryInterface(node);
      nsCOMPtr<nsIURI> uri;
      if (ilc && NS_SUCCEEDED(ilc->GetCurrentURI(getter_AddRefs(uri))) && uri) {
        nsAutoCString spec; uri->GetSpec(spec);
        CopyUTF8toUTF16(spec, imgSrc);
        nsCOMPtr<nsIDOMElement> ie = do_QueryInterface(node);
        if (ie) ie->GetAttribute(NS_LITERAL_STRING("alt"), imgAlt);
      }
    }
    if (depth >= 2) imgLooked = true;
    if (!href.IsEmpty() && (!imgSrc.IsEmpty() || imgLooked)) break;
    nsCOMPtr<nsIDOMNode> p; node->GetParentNode(getter_AddRefs(p)); node = p;
  }
  // Editable: tag-based, same spirit as the clickAt VKB classifier (INPUT/TEXTAREA).
  bool editable = tag.LowerCaseEqualsLiteral("input") || tag.LowerCaseEqualsLiteral("textarea");
  if (editable) {   // an image button is an image to a hold, not a field
    nsAutoString type; el->GetAttribute(NS_LITERAL_STRING("type"), type);
    if (type.LowerCaseEqualsLiteral("image")) editable = false;
  }
  // The answer is composed in JihadHoldAnswer.h (T-707: a pure function, its rules tested on the host by
  // render/goanna/test/linkparts_test.cpp): the two addresses whole up to 4096 bytes, an email or phone link's kind and
  // copy (cavekit-email-phone-links.md R1-R3, read from the WHOLE address), the answer inside one YAP message. The
  // adapter's schema (kJihadHitTestSchema) names every field it writes, so this daemon and that adapter ship together.
  auto utf8 = [](const nsAString& a) { const NS_ConvertUTF16toUTF8 s(a); return std::string(s.get(), s.Length()); };
  jihad::HoldFacts facts;
  facts.x = x; facts.y = y; facts.editable = editable;
  facts.tag = utf8(tag); facts.href = utf8(href); facts.linkText = utf8(linkText);
  facts.imgSrc = utf8(imgSrc); facts.imgAlt = utf8(imgAlt);
  // the page's own turn first: the same answer with isLink and isImage false (the addresses stay in it for the card
  // to keep), so no card claims the hold and it is passed on
  const bool pageFirst = withheld && (!href.IsEmpty() || !imgSrc.IsEmpty()) && jihadPageListensForHold(deep);
  if (pageFirst) *withheld = true;
  *json = jihad::HoldAnswerJson(facts, pageFirst);
}

// T-687 (cavekit-image-menu.md): the element under a viewport point, frames entered: an <iframe> or <frame> at the point
// is looked into at the point moved into its content box, three deep at most. A frame of another origin is entered as
// well: this is the browser asking, as a hold on it would.
static already_AddRefed<nsIDOMElement> jihadDeepElementAt(nsIDOMWindowUtils* top, float x, float y) {
  nsCOMPtr<nsIDOMWindowUtils> u = top;
  nsCOMPtr<nsIDOMElement> el;
  for (int depth = 0; depth < 4 && u; ++depth) {
    el = engine_calls::ElementAt(u, x, y);
    if (!el) return nullptr;
    // the frame's document by its frame loader (jihadFrameDocShell), never GetContentDocument: that asks for the
    // subject principal with no script running and the engine aborts (the daemon died at the framed image in the three
    // shells, docs/rounds/t687-2026-11-27; the same trap as a hold on a framed field, 2026-11-16)
    nsCOMPtr<nsIDOMDocument> cd;
    {
      nsCOMPtr<nsIDocShell> ds = jihadFrameDocShell(el);
      nsCOMPtr<nsIContentViewer> cv; if (ds) ds->GetContentViewer(getter_AddRefs(cv));
      if (cv) cv->GetDOMDocument(getter_AddRefs(cd));
    }
    if (!cd) break;
    nsCOMPtr<nsIDOMClientRect> r;
    el->GetBoundingClientRect(getter_AddRefs(r));
    float l = 0, t = 0;
    if (r) { r->GetLeft(&l); r->GetTop(&t); }
    int32_t cl = 0, ct = 0;
    el->GetClientLeft(&cl); el->GetClientTop(&ct);
    x -= l + cl; y -= t + ct;
    nsCOMPtr<mozIDOMWindowProxy> w;
    cd->GetDefaultView(getter_AddRefs(w));
    nsCOMPtr<nsIInterfaceRequestor> ir = do_QueryInterface(w);
    nsCOMPtr<nsIDOMWindowUtils> fu;
    if (ir) ir->GetInterface(NS_GET_IID(nsIDOMWindowUtils), getter_AddRefs(fu));
    if (!fu) break;
    u = fu;
  }
  return el.forget();
}

// The image element at the point or one of its two nearest ancestors (a hold lands on the image itself, or on a box laid
// over it by its page), with its loading content: the one interface an <img>, an <input type=image> and an SVG <image>
// share, which knows the source shown.
static bool jihadImageNodeAt(nsIDOMWindowUtils* u, int x, int y, nsCOMPtr<nsIDOMElement>* elOut,
                             nsCOMPtr<nsIImageLoadingContent>* ilcOut, nsCOMPtr<nsIURI>* uriOut) {
  nsCOMPtr<nsIDOMElement> el = jihadDeepElementAt(u, (float)x, (float)y);
  nsCOMPtr<nsIDOMNode> node = do_QueryInterface(el);
  for (int depth = 0; node && depth < 3; ++depth) {
    nsCOMPtr<nsIImageLoadingContent> ilc = do_QueryInterface(node);
    nsCOMPtr<nsIURI> uri;
    if (ilc && NS_SUCCEEDED(ilc->GetCurrentURI(getter_AddRefs(uri))) && uri) {
      *elOut = do_QueryInterface(node); *ilcOut = ilc; *uriOut = uri;
      return true;
    }
    nsCOMPtr<nsIDOMNode> p;
    node->GetParentNode(getter_AddRefs(p));
    node = p;
  }
  return false;
}

bool GoannaRenderPage::ImageAt(int x, int y, ImageInfo* out) {
  if (!mChrome || !mChrome->mBrowser || !out) return false;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return false;
  nsCOMPtr<nsIDOMElement> el; nsCOMPtr<nsIImageLoadingContent> ilc; nsCOMPtr<nsIURI> uri;
  if (!jihadImageNodeAt(u, x, y, &el, &ilc, &uri)) return false;
  nsAutoCString spec;
  uri->GetSpec(spec);
  out->src = spec.get();
  nsAutoString v;
  nsCOMPtr<nsIDOMNode> n = do_QueryInterface(el);
  if (n && NS_SUCCEEDED(n->GetDOMBaseURI(v))) out->baseUri = NS_ConvertUTF16toUTF8(v).get();
  v.Truncate(); el->GetAttribute(NS_LITERAL_STRING("title"), v); out->title = NS_ConvertUTF16toUTF8(v).get();
  v.Truncate(); el->GetAttribute(NS_LITERAL_STRING("alt"), v); out->alt = NS_ConvertUTF16toUTF8(v).get();
  nsCOMPtr<imgIRequest> req;
  ilc->GetRequest(nsIImageLoadingContent::CURRENT_REQUEST, getter_AddRefs(req));
  if (req) {
    char* mime = nullptr;
    if (NS_SUCCEEDED(req->GetMimeType(&mime)) && mime) { out->mime = mime; free(mime); }
    nsCOMPtr<imgIContainer> img;
    if (NS_SUCCEEDED(req->GetImage(getter_AddRefs(img))) && img) {
      int32_t w = 0, h = 0;
      img->GetWidth(&w); img->GetHeight(&h);
      out->width = w; out->height = h;
    }
  }
  return true;
}

// A name for the saved image from its address (the last part of its path, its query and fragment dropped), or "image"
// for a data: or blob: address or one with no name: letters, digits, dot, dash and underscore only, no leading dot, at
// most 80 characters, and the extension of its type when it has none of its own.
static std::string jihadImageFileName(nsIURI* uri, const std::string& mime) {
  std::string name;
  nsCOMPtr<nsIURL> url = do_QueryInterface(uri);
  if (url) { nsAutoCString fn; if (NS_SUCCEEDED(url->GetFileName(fn))) name = fn.get(); }
  std::string clean;
  for (char c : name) {
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.' || c == '-' || c == '_') clean.push_back(c);
    else if (!clean.empty() && clean.back() != '_') clean.push_back('_');
  }
  while (!clean.empty() && clean[0] == '.') clean.erase(0, 1);
  if (clean.size() > 80) clean.resize(80);
  if (clean.empty()) clean = "image";
  std::string ext;
  static const struct { const char* mime; const char* ext; } kTypes[] = {
    {"image/jpeg", ".jpg"}, {"image/png", ".png"}, {"image/gif", ".gif"}, {"image/webp", ".webp"}, {"image/bmp", ".bmp"},
    {"image/svg+xml", ".svg"}, {"image/x-icon", ".ico"}, {"image/vnd.microsoft.icon", ".ico"}};
  for (const auto& k : kTypes) if (mime == k.mime) ext = k.ext;
  const size_t dot = clean.rfind('.');
  if (dot == std::string::npos || dot == 0 || clean.size() - dot > 6) clean += ext.empty() ? ".img" : ext;
  else if (!ext.empty()) {
    // a name that ends in another type's extension (a JPEG served as photo.php) takes its own type's: the media index
    // and the wallpaper import go by the name's end (the review of 2026-11-30, F-009)
    std::string have = clean.substr(dot);
    for (char& c : have) c = (char)tolower((unsigned char)c);
    const bool same = have == ext || (mime == "image/jpeg" && have == ".jpeg") || (mime == "image/svg+xml" && have == ".svgz");
    if (!same) clean = clean.substr(0, dot) + ext;
  }
  return clean;
}

static const size_t kJihadImageAddressMax = 4096;   // cavekit-image-menu.md R3: the clipboard's bound for an address
static const int64_t kJihadCopyImageMaxBytes = 16 * 1024 * 1024;   // the frame decoded, held a second time

// The frame an image shows NOW, as PNG bytes (cavekit-image-menu.md R2: "an animated image is copied as the frame
// shown"). The engine's own tool (imgITools::EncodeImage) takes an animation's FIRST frame whatever is on the screen
// (the Codex review of 2026-11-30, F9); this takes the container's current frame and gives its pixels to the PNG
// encoder. A frame with no alpha of its own (a JPEG's, an opaque GIF's) has an unused fourth byte: made opaque here,
// or the encoder would read it as transparency.
static bool jihadEncodeShownFrame(imgIContainer* img, std::string* out) {
  using namespace mozilla::gfx;
  RefPtr<SourceSurface> frame = img->GetFrame(imgIContainer::FRAME_CURRENT, imgIContainer::FLAG_SYNC_DECODE);
  if (!frame) return false;
  RefPtr<DataSourceSurface> data = frame->GetDataSurface();
  if (!data) return false;
  const SurfaceFormat fmt = data->GetFormat();
  if (fmt != SurfaceFormat::B8G8R8A8 && fmt != SurfaceFormat::B8G8R8X8) return false;
  const IntSize size = data->GetSize();
  DataSourceSurface::MappedSurface map;
  if (size.width <= 0 || size.height <= 0 || !data->Map(DataSourceSurface::MapType::READ, &map)) return false;
  std::string px;
  px.resize((size_t)size.width * 4 * (size_t)size.height);
  for (int y = 0; y < size.height; ++y) {
    const uint8_t* src = map.mData + (size_t)y * map.mStride;
    uint8_t* dst = (uint8_t*)&px[(size_t)y * size.width * 4];
    memcpy(dst, src, (size_t)size.width * 4);
    if (fmt == SurfaceFormat::B8G8R8X8) for (int x = 0; x < size.width; ++x) dst[x * 4 + 3] = 0xff;
  }
  data->Unmap();
  nsCOMPtr<imgIEncoder> enc = do_CreateInstance("@mozilla.org/image/encoder;2?type=image/png");
  if (!enc || NS_FAILED(enc->InitFromData((const uint8_t*)px.data(), (uint32_t)px.size(), (uint32_t)size.width, (uint32_t)size.height,
                                          (uint32_t)size.width * 4, imgIEncoder::INPUT_FORMAT_HOSTARGB, EmptyString()))) return false;
  nsCOMPtr<nsIInputStream> in = do_QueryInterface(enc);
  if (!in) return false;
  out->clear();
  char buf[16384]; uint32_t got = 0;
  while (NS_SUCCEEDED(in->Read(buf, sizeof buf, &got)) && got > 0) out->append(buf, got);
  return !out->empty();
}
static long long jihadWallMs() { struct timeval tv; gettimeofday(&tv, nullptr); return (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000; }

// The persist's end, on the main thread: the file whole, or nothing left.
class JihadImageSave final : public nsIWebProgressListener {
public:
  NS_DECL_ISUPPORTS
  JihadImageSave(nsIWebBrowserPersist* p, const std::string& path, std::function<void(bool, const std::string&)> done)
    : mPersist(p), mPath(path), mDone(std::move(done)) {}
  // The persist may end inside SaveURI itself (a file it cannot open: its EndDownload runs this listener before SaveURI
  // returns its failure). Until SaveURI has returned, an end is kept, not answered: a failed SaveURI is answered by
  // its caller alone (one answer a question, the review of 2026-11-30, F-008), a begun one answers here.
  void Arm() {
    mArmed = true;
    if (mEnded && mDone) { auto done = std::move(mDone); mDone = nullptr; done(mEndedOk, mEndedOk ? mPath : mEndedWhy); }
  }
  void Disarm() { mDone = nullptr; }
  NS_IMETHOD OnStateChange(nsIWebProgress*, nsIRequest* aRequest, uint32_t aFlags, nsresult aStatus) override {
    if (!(aFlags & nsIWebProgressListener::STATE_STOP) || !(aFlags & nsIWebProgressListener::STATE_IS_NETWORK) || !mDone || mEnded) return NS_OK;
    // The persist's reference may be this object's last. The cycle (this -> mPersist -> this) was broken here once, by
    // SetProgressListener(nullptr): that deleted this object in the middle of this call, and the answer read its freed
    // path (the daemon died at 0xe5e5e5e5 at its first save on the device, docs/rounds/t689-2026-11-27). Now this
    // object is held to the end of the call, and the persist breaks the cycle itself: its EndDownload clears its
    // listener right after this notification (nsWebBrowserPersist.cpp), this object goes, and its reference to the
    // persist with it, which the persist's channel still holds until it returns.
    RefPtr<JihadImageSave> grip(this);
    struct stat st;
    const std::string path = mPath;
    // an answer that is not the image (the copy gone from the cache and the server refusing a second request: 403, 404)
    // is not saved as if it were: the persist writes whatever body comes (T-689, cavekit-image-menu.md R4 "the image gone")
    bool refused = false, encoded = false;
    nsCOMPtr<nsIHttpChannel> http = do_QueryInterface(aRequest);
    if (http) {
      bool good = true; if (NS_SUCCEEDED(http->GetRequestSucceeded(&good)) && !good) refused = true;
      nsAutoCString enc;
      encoded = NS_SUCCEEDED(http->GetResponseHeader(NS_LITERAL_CSTRING("Content-Encoding"), enc)) && !enc.IsEmpty();
    }
    // A file shorter than what was sent is not a saved one (the review of 2026-11-30, F-001): the persist writes through
    // a 32 KB buffer whose last part goes out when the stream is closed, and a close that fails for want of room tells
    // nobody. The stream is closed by now (the persist drops its output before this notice). The length is the
    // channel's, where the body was not sent encoded (the file then holds the decoded bytes, of another length).
    int64_t want = -1;
    nsCOMPtr<nsIChannel> ch = do_QueryInterface(aRequest);
    if (ch && !encoded) ch->GetContentLength(&want);
    const bool have = stat(path.c_str(), &st) == 0;
    const bool cut = have && want > 0 && (int64_t)st.st_size != want;
    struct statvfs vf;
    const size_t slash = path.rfind('/');
    const bool noRoom = slash != std::string::npos && statvfs(path.substr(0, slash).c_str(), &vf) == 0 && vf.f_bavail == 0;
    const bool ok = !refused && NS_SUCCEEDED(aStatus) && NS_SUCCEEDED(mWriteStatus) && have && st.st_size > 0 && !cut;
    if (!ok) unlink(path.c_str());
    else chmod(path.c_str(), 0644);
    // why not, for the person (the card says it after its own words): the persist's error notice names a full or a
    // read-only storage (OnStatusChange, before its end); a file cut short, or nothing written with no room left, is a
    // full storage too; anything else is the image no longer to be had
    const char* why = "the image is no longer available";
    if (mWriteStatus == NS_ERROR_FILE_DISK_FULL || mWriteStatus == NS_ERROR_FILE_NO_DEVICE_SPACE || cut || (!refused && noRoom)) why = "the storage is full";
    else if (mWriteStatus == NS_ERROR_FILE_READ_ONLY || mWriteStatus == NS_ERROR_FILE_ACCESS_DENIED) why = "the storage is not available";
    mEnded = true; mEndedOk = ok; mEndedWhy = why;
    if (!mArmed) return NS_OK;
    auto done = std::move(mDone);
    mDone = nullptr;
    done(ok, ok ? path : std::string(why));
    return NS_OK;
  }
  NS_IMETHOD OnProgressChange(nsIWebProgress*, nsIRequest*, int32_t, int32_t, int32_t, int32_t) override { return NS_OK; }
  NS_IMETHOD OnLocationChange(nsIWebProgress*, nsIRequest*, nsIURI*, uint32_t) override { return NS_OK; }
  NS_IMETHOD OnStatusChange(nsIWebProgress*, nsIRequest*, nsresult aStatus, const char16_t*) override {
    if (NS_FAILED(aStatus) && NS_SUCCEEDED(mWriteStatus)) mWriteStatus = aStatus;   // the persist's SendErrorStatusChange
    return NS_OK;
  }
  NS_IMETHOD OnSecurityChange(nsIWebProgress*, nsIRequest*, uint32_t) override { return NS_OK; }
private:
  ~JihadImageSave() {}
  nsCOMPtr<nsIWebBrowserPersist> mPersist;
  std::string mPath;
  nsresult mWriteStatus = NS_OK;
  bool mArmed = false, mEnded = false, mEndedOk = false;
  std::string mEndedWhy;
  std::function<void(bool, const std::string&)> mDone;
};
NS_IMPL_ISUPPORTS(JihadImageSave, nsIWebProgressListener)

bool GoannaRenderPage::SaveImageAt(int x, int y, const std::string& dir, std::function<void(bool, const std::string&)> done, std::string* why,
                                   bool forWallpaper) {
  if (why) *why = "no image there";
  if (!mChrome || !mChrome->mBrowser || dir.empty()) return false;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return false;
  nsCOMPtr<nsIDOMElement> el; nsCOMPtr<nsIImageLoadingContent> ilc; nsCOMPtr<nsIURI> uri;
  if (!jihadImageNodeAt(u, x, y, &el, &ilc, &uri)) return false;
  // from here on there is an image, and what fails is the way to its bytes (a blob: address its page has revoked)
  if (why) *why = "the image is no longer available";
  std::string mime;
  nsCOMPtr<imgIRequest> req;
  ilc->GetRequest(nsIImageLoadingContent::CURRENT_REQUEST, getter_AddRefs(req));
  if (req) { char* m = nullptr; if (NS_SUCCEEDED(req->GetMimeType(&m)) && m) { mime = m; free(m); } }
  // a name of its own: "-2", "-3"... before the extension while one by that name is there (a second copy is a second file)
  std::string base = jihadImageFileName(uri, mime);
  size_t dot = base.rfind('.');
  // For the wallpaper: only JPEG and PNG are read by every system's import (webOS 3.0.5's "must be PNG or JPG"); any
  // other picture with pixels of its own (GIF, WebP, BMP, an icon) goes as a PNG of the frame shown. An SVG has no
  // pixels of its own to make a wallpaper of: it goes as it is and the system says no.
  const bool convert = forWallpaper && mime != "image/jpeg" && mime != "image/png" && mime != "image/svg+xml";
  if (convert) { base = base.substr(0, dot) + ".png"; dot = base.rfind('.'); }
  if (forWallpaper) {
    // ... and a name the system's wallpaper folder has not seen: its import names its copy by this file's name, removes
    // an older wallpaper of that name first, and the system does not draw again a wallpaper whose file name is the one
    // it has (two pictures both called image.png, a data: and a blob: one)
    char tag[16];
    snprintf(tag, sizeof tag, "-%06llx", (unsigned long long)(jihadWallMs() & 0xffffff));
    base = base.substr(0, dot) + tag + base.substr(dot);
    dot = base.rfind('.');
  }
  std::string path = dir + "/" + base;
  for (int k = 2; access(path.c_str(), F_OK) == 0 && k < 1000; ++k)
    path = dir + "/" + base.substr(0, dot) + "-" + std::to_string(k) + base.substr(dot);
  if (access(path.c_str(), F_OK) == 0) return false;
  if (convert) {
    nsCOMPtr<imgIContainer> img;
    if (!req || NS_FAILED(req->GetImage(getter_AddRefs(img))) || !img) return false;
    int32_t w = 0, h = 0;
    img->GetWidth(&w); img->GetHeight(&h);
    if (w <= 0 || h <= 0) return false;
    if ((int64_t)w * h * 4 > kJihadCopyImageMaxBytes) { if (why) *why = "the image is too large"; return false; }
    std::string png;
    if (!jihadEncodeShownFrame(img, &png)) return false;
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) { if (why) *why = "the storage is not available"; return false; }
    const bool wrote = fwrite(png.data(), 1, png.size(), f) == png.size();
    if (fclose(f) != 0 || !wrote) { unlink(path.c_str()); if (why) *why = "the storage is full"; return false; }
    chmod(path.c_str(), 0644);
    done(true, path);
    return true;
  }
  nsCOMPtr<nsIFile> file = do_CreateInstance("@mozilla.org/file/local;1");
  if (!file || NS_FAILED(file->InitWithNativePath(nsDependentCString(path.c_str())))) return false;
  // the page's document: the referrer, and its load context (its cookies, private or not)
  nsCOMPtr<nsIDOMDocument> doc;
  el->GetOwnerDocument(getter_AddRefs(doc));
  nsCOMPtr<nsIURI> referrer;
  nsCOMPtr<nsILoadContext> lc;
  if (doc) {
    nsAutoString du; doc->GetDocumentURI(du);
    nsCOMPtr<nsIIOService> ios = do_GetService("@mozilla.org/network/io-service;1");
    if (ios) ios->NewURI(NS_ConvertUTF16toUTF8(du), nullptr, nullptr, getter_AddRefs(referrer));
    nsCOMPtr<mozIDOMWindowProxy> w; doc->GetDefaultView(getter_AddRefs(w));
    nsCOMPtr<nsIInterfaceRequestor> ir = do_QueryInterface(w);
    if (ir) { nsCOMPtr<nsIDocShell> ds; ir->GetInterface(NS_GET_IID(nsIDocShell), getter_AddRefs(ds)); lc = do_QueryInterface(ds); }
  }
  nsCOMPtr<nsIWebBrowserPersist> persist = do_CreateInstance("@mozilla.org/embedding/browser/nsWebBrowserPersist;1");
  if (!persist) return false;
  persist->SetPersistFlags(nsIWebBrowserPersist::PERSIST_FLAGS_FROM_CACHE |
                           nsIWebBrowserPersist::PERSIST_FLAGS_CLEANUP_ON_FAILURE |
                           nsIWebBrowserPersist::PERSIST_FLAGS_DONT_CHANGE_FILENAMES);
  if (forWallpaper) {
    // the scratch file there before the persist opens it: the folder is then never empty while a save is on its way,
    // so another shell's daemon ending its own wallpaper cannot remove the folder under this one (the review, F-005)
    const int fd = open(path.c_str(), O_CREAT | O_EXCL | O_WRONLY | O_NOFOLLOW, 0644);
    if (fd < 0) { if (why) *why = errno == ENOSPC ? "the storage is full" : "the storage is not available"; return false; }
    close(fd);
  }
  RefPtr<JihadImageSave> l = new JihadImageSave(persist, path, std::move(done));
  persist->SetProgressListener(l);
  nsresult rv = persist->SaveURI(uri, nullptr, referrer, /* referrer policy: the default */ 0, nullptr, nullptr, file, lc);
  if (NS_FAILED(rv)) { l->Disarm(); persist->SetProgressListener(nullptr); unlink(path.c_str()); return false; }
  l->Arm();
  return true;
}

// T-688: the address of the picture Copy Image put on the engine's clipboard last (process-wide, as the clipboard).
// The card puts the same address on the system's clipboard as text; the card's Paste of exactly that text into a rich
// editor is the picture's paste (InsertText), anything else the text's.
static std::string gJihadHeldImageSrc;
// ... and the picture itself, PNG, held here and not on the engine's clipboard: it is put there only for the moment of
// that paste and taken off after it, so no other paste of the engine's (a hardware keyboard's Ctrl+V) ever brings back
// a picture older than the clipboard's text
static std::string gJihadHeldImagePng;

bool GoannaRenderPage::CopyImageAt(int x, int y, std::string* src, std::string* why) {
  *why = "no image there";
  if (!mChrome || !mChrome->mBrowser) return false;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return false;
  nsCOMPtr<nsIDOMElement> el; nsCOMPtr<nsIImageLoadingContent> ilc; nsCOMPtr<nsIURI> uri;
  if (!jihadImageNodeAt(u, x, y, &el, &ilc, &uri)) return false;
  nsCOMPtr<imgIRequest> req;
  ilc->GetRequest(nsIImageLoadingContent::CURRENT_REQUEST, getter_AddRefs(req));
  nsCOMPtr<imgIContainer> img;
  if (!req || NS_FAILED(req->GetImage(getter_AddRefs(img))) || !img) { *why = "the image is not loaded"; return false; }
  int32_t w = 0, h = 0;
  img->GetWidth(&w); img->GetHeight(&h);
  if (w <= 0 || h <= 0) { *why = "the image has no size"; return false; }
  if ((int64_t)w * h * 4 > kJihadCopyImageMaxBytes) { *why = "the image is too large to copy"; return false; }
  nsCOMPtr<nsIClipboard> cb = do_GetService("@mozilla.org/widget/clipboard;1");
  if (!cb) { *why = "no clipboard"; return false; }
  std::string bytes;
  if (!jihadEncodeShownFrame(img, &bytes)) { *why = "the image could not be drawn"; return false; }
  gJihadHeldImagePng.swap(bytes);
  nsAutoCString spec; uri->GetSpec(spec);
  // The card's text for this picture: a data: image's address can be megabytes, the card's channel holds 16 KB a
  // message and sends a string that does not fit EMPTY, and the card then said "The image could not be copied" of a
  // picture that was (the verifier, 2026-11-30). What the card pastes back is matched against the same text.
  // An address of another scheme goes whole while a message holds it (12000 bytes, as a paste's pieces): it IS the
  // clipboard's text (R2). A data: address past the bound, and any past 12000, is cut short of the bound and ends in
  // "#" and sixteen hex digits of a hash of the whole: two pictures whose addresses begin alike (two exports of one
  // canvas) are two texts, so a picture copied in another interface is never matched by this daemon's older one.
  std::string token = spec.get();
  if (token.size() > kJihadImageAddressMax && (token.compare(0, 5, "data:") == 0 || token.size() > 12000)) {
    uint64_t hsh = 1469598103934665603ULL;
    for (unsigned char c : token) hsh = (hsh ^ c) * 1099511628211ULL;
    char tail[24]; snprintf(tail, sizeof tail, "#%016llx", (unsigned long long)hsh);
    size_t n = kJihadImageAddressMax - 17;
    while (n > 0 && ((unsigned char)token[n] & 0xC0) == 0x80) --n;
    token.resize(n);
    token += tail;
  }
  gJihadHeldImageSrc = token;
  *src = token;
  why->clear();
  return true;
}

// The card's Paste of the held picture's address into a rich editor (a contentEditable element or a document in design
// mode) of this page: the engine's own paste from its clipboard, which fires the page's paste event with the picture as
// a file and puts it in as an <img>. True when it went so; false leaves the text to be inserted as usual.
static bool jihadPasteHeldImage(nsIWebBrowser* wb, const char* text) {
  if (!wb || !text || gJihadHeldImageSrc.empty() || gJihadHeldImageSrc != text) return false;
  nsCOMPtr<mozIDOMWindowProxy> top;
  wb->GetContentDOMWindow(getter_AddRefs(top));
  nsCOMPtr<nsIFocusManager> fm = do_GetService("@mozilla.org/focus-manager;1");
  if (!top || !fm) return false;
  nsCOMPtr<mozIDOMWindowProxy> fw; nsCOMPtr<nsIDOMElement> fe;
  fm->GetFocusedElementForWindow(top, true, getter_AddRefs(fw), getter_AddRefs(fe));
  bool rich = false;
  nsCOMPtr<nsIDOMHTMLElement> he = do_QueryInterface(fe);
  if (he) he->GetIsContentEditable(&rich);
  if (!rich && fw) {
    nsCOMPtr<nsIDOMWindow> dw = do_QueryInterface(fw);
    nsCOMPtr<nsIInterfaceRequestor> ir = do_QueryInterface(fw);
    nsCOMPtr<nsIDocShell> ds; if (ir) ir->GetInterface(NS_GET_IID(nsIDocShell), getter_AddRefs(ds));
    nsCOMPtr<nsIContentViewer> cv; if (ds) ds->GetContentViewer(getter_AddRefs(cv));
    nsCOMPtr<nsIDOMDocument> d; if (cv) cv->GetDOMDocument(getter_AddRefs(d));
    nsCOMPtr<nsIDOMHTMLDocument> hd = do_QueryInterface(d);
    nsAutoString mode; if (hd) hd->GetDesignMode(mode);
    rich = mode.EqualsLiteral("on");
  }
  if (!rich || !fw) return false;
  nsCOMPtr<nsIInterfaceRequestor> ir = do_QueryInterface(fw);
  nsCOMPtr<nsIDocShell> ds; if (ir) ir->GetInterface(NS_GET_IID(nsIDocShell), getter_AddRefs(ds));
  nsCOMPtr<nsIInterfaceRequestor> dsr = do_QueryInterface(ds);
  // The caret inside the focused editor first (2026-11-28, image-menu-daemon in three shells: no paste event, no <img>).
  // A contentEditable element focused by a script gets no caret of its own (the editor places one only for a document
  // in design mode: EditorBase::InitializeSelection), so the selection stayed where it was, the paste event went to that
  // place's element and the editor refused to insert outside its editing host. A person's tap puts the caret there; the
  // focus alone now does too, at the editor's end, where a paste into a focused editor is expected.
  if (he) {
    bool editable = false; he->GetIsContentEditable(&editable);
    nsCOMPtr<nsINode> host = do_QueryInterface(fe);
    nsCOMPtr<nsISelectionDisplay> disp; if (dsr) dsr->GetInterface(NS_GET_IID(nsISelectionDisplay), getter_AddRefs(disp));
    nsCOMPtr<nsISelectionController> ctl = do_QueryInterface(disp);
    nsCOMPtr<nsISelection> sel; if (ctl) ctl->GetSelection(nsISelectionController::SELECTION_NORMAL, getter_AddRefs(sel));
    nsCOMPtr<nsIDOMNode> focusNode; if (sel) sel->GetFocusNode(getter_AddRefs(focusNode));
    nsCOMPtr<nsINode> at = do_QueryInterface(focusNode);
    bool inside = false;
    for (nsINode* n = at; n && !inside; n = n->GetParentNode()) inside = n == host;
    if (editable && host && sel && !inside) {
      sel->Collapse(fe, (int32_t)host->GetChildCount());
      fprintf(stderr, "[jihad-bs] paste: the caret put at the focused editor's end (the selection stood outside it)\n");
    }
  }
  nsCOMPtr<nsICommandManager> cm; if (dsr) dsr->GetInterface(NS_GET_IID(nsICommandManager), getter_AddRefs(cm));
  nsCOMPtr<nsIClipboard> cb = do_GetService("@mozilla.org/widget/clipboard;1");
  nsCOMPtr<nsITransferable> t = do_CreateInstance("@mozilla.org/widget/transferable;1");
  nsCOMPtr<nsIStringInputStream> st = do_CreateInstance("@mozilla.org/io/string-input-stream;1");
  if (!cm || !cb || !t || !st || gJihadHeldImagePng.empty()) return false;
  st->SetData(gJihadHeldImagePng.data(), (int32_t)gJihadHeldImagePng.size());
  t->Init(nullptr);
  t->AddDataFlavor("image/png");
  t->SetTransferData("image/png", st, sizeof(nsIInputStream*));
  if (NS_FAILED(cb->SetData(t, nullptr, nsIClipboard::kGlobalClipboard))) return false;
  nsresult rv = cm->DoCommand("cmd_paste", nullptr, fw);
  cb->EmptyClipboard(nsIClipboard::kGlobalClipboard);
  fprintf(stderr, "[jihad-bs] paste: the copied picture into a rich editor (%s)\n", NS_SUCCEEDED(rv) ? "pasted" : "failed");
  return NS_SUCCEEDED(rv);
}

// T-643 (2026-11-11): the block a double tap zooms to is chosen by what the element IS in the layout, its
// computed `display`, as Fennec and Pale Moon choose it (mobile/android/chrome/content/browser.js,
// _shouldZoomToElement: anything but an inline box), not by a list of tag names: a <span> or an <a> styled
// display:block (a card, a tile, a column of a CSS grid) is a block, a <div> styled display:inline is not,
// and a custom element is whatever its style says. Their two exceptions are kept: a list item (its marker
// lies outside its box, so the fit cut the bullets off) and a quote (indented: the fit lost the text's
// place in its column) go on to the list and to the block around the quote. Ours are kept too: a picture,
// a video or a canvas is a target although it is an inline box (the old list had them: a double tap on a
// photo fits the photo), and the parts of a table that are not boxes of their own (rows, row groups,
// columns) are passed over for the cell below them or the table above.
// Returns 1 for a target, 0 for not one, -1 when the engine gave no style (the caller falls back on the tag).
static int jihadZoomTargetByDisplay(nsIDOMWindowUtils* u, nsIDOMElement* e, const std::string& tag) {
  if (tag == "li" || tag == "blockquote" || tag == "q") return 0;
  if (tag == "img" || tag == "video" || tag == "canvas" || tag == "svg" || tag == "object" || tag == "embed")
    return 1;
  nsAutoString disp16;
  if (NS_FAILED(u->GetVisitedDependentComputedStyle(e, EmptyString(), NS_LITERAL_STRING("display"), disp16)) ||
      disp16.IsEmpty())
    return -1;
  NS_ConvertUTF16toUTF8 d8(disp16);
  const std::string d = d8.get();
  if (d == "none" || d == "contents") return 0;
  if (d.compare(0, 6, "inline") == 0 && d != "inline-block" && d != "inline-table" &&
      d != "inline-flex" && d != "inline-grid")
    return 0;                                  // inline, and the engine's inline-box / inline-stack
  if (d.compare(0, 4, "ruby") == 0) return 0;
  if (d == "table-row" || d == "table-row-group" || d == "table-header-group" ||
      d == "table-footer-group" || d == "table-column" || d == "table-column-group")
    return 0;
  return 1;   // block, list-item, flex, grid, table, table-cell, table-caption, inline-block, -moz-box, …
}

bool GoannaRenderPage::SmartZoomBlockAt(int x, int y, int* left, int* top, int* right, int* bottom) {
  if (!mChrome || !mChrome->mBrowser) return false;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return false;
  nsCOMPtr<nsIDOMElement> el = engine_calls::ElementAt(u, (float)x, (float)y);
  nsCOMPtr<nsIDOMNode> node = do_QueryInterface(el);
  // the rule before T-643, now only for an element the engine gives no computed style for
  static const char* const kBlocks[] = {
    "p", "li", "td", "th", "dd", "dt", "pre", "blockquote", "figure", "img", "video", "canvas",
    "h1", "h2", "h3", "h4", "h5", "h6", "article", "section", "div", "table", "ul", "ol", "form",
    "aside", "nav", "header", "footer", "main", nullptr };
  for (int depth = 0; node && depth < 64; ++depth) {
    nsCOMPtr<nsIDOMElement> e = do_QueryInterface(node);
    if (e) {
      nsAutoString tag16; e->GetTagName(tag16);
      NS_ConvertUTF16toUTF8 tag8(tag16);
      std::string tag = tag8.get();
      for (char& c : tag) c = (char)tolower((unsigned char)c);
      if (tag == "body" || tag == "html") break;   // the whole page: no block
      int byDisplay = jihadZoomTargetByDisplay(u, e, tag);
      bool block = byDisplay > 0;
      if (byDisplay < 0)
        for (int i = 0; kBlocks[i] && !block; ++i) block = (tag == kBlocks[i]);
      if (block) {
        nsCOMPtr<nsIDOMClientRect> r; e->GetBoundingClientRect(getter_AddRefs(r));
        float l = 0, t = 0, w = 0, h = 0;
        if (r) { r->GetLeft(&l); r->GetTop(&t); r->GetWidth(&w); r->GetHeight(&h); }
        // The adapter fits the block's width to the card (zoom = card / (width + 20)); a block
        // narrower than a third of the card makes a zoom past 3, where the first block met was a
        // 104 px infobox cell on desktop Wikipedia (6.2x, then a grey card: T-524, 2026-10-24).
        // Climb to one at least that wide (the infobox table, the column), as Safari's double tap
        // and the stock browser's WebKit did. (With T-643's rule this is also what passes over the
        // small non-inline boxes a tag list never met: an inline-block button, a flex item's icon.)
        float minW = mWidth > 0 ? (float)mWidth / 3.0f - 20.0f : 60.0f;
        if (minW < 60.0f) minW = 60.0f;
        if (w >= minW && h >= 8.0f) {
          *left = (int)(l + 0.5f); *top = (int)(t + 0.5f);
          *right = (int)(l + w + 0.5f); *bottom = (int)(t + h + 0.5f);
          return true;
        }
      }
    }
    nsCOMPtr<nsIDOMNode> p; node->GetParentNode(getter_AddRefs(p)); node = p;
  }
  return false;
}

void GoannaRenderPage::KeepHeldEditable() {
  if (!mChrome) return;
  mChrome->mHeldEditable = mChrome->mEditableAt;
  mChrome->mHeldEditableMs = jihadInputNowMs();
}

void GoannaRenderPage::DropHeldEditable() { if (mChrome) mChrome->mHeldEditable = nullptr; }

// Text is on its way and no field has the focus, while a hold was on one within the last minute.
bool GoannaRenderPage::HeldEditableWaits() {
  if (!mChrome || !mChrome->mHeldEditable || mChrome->mFocusedEditable) return false;
  if (jihadInputNowMs() - mChrome->mHeldEditableMs > 60000) { mChrome->mHeldEditable = nullptr; return false; }
  return true;
}

// The field a hold was on, focused again (T-691): from the pump's guarded part only, since Focus() flushes layout and
// runs the page's blur and focus handlers (the review of 2026-11-30, H-001). It stays kept after it: a paste comes in
// several pieces, and a blur still owed from the keyboard's going down may land between two of them.
void GoannaRenderPage::FocusHeldEditable() {
  if (!HeldEditableWaits()) return;
  nsCOMPtr<nsIDOMElement> held = do_QueryReferent(mChrome->mHeldEditable);
  // still in a document its window shows, and still a field that takes edits (a page may make it read-only at its
  // blur: H-004)
  nsCOMPtr<nsIDOMNode> hn = do_QueryInterface(held);
  nsCOMPtr<nsIDOMDocument> od; if (hn) hn->GetOwnerDocument(getter_AddRefs(od));
  nsCOMPtr<mozIDOMWindowProxy> view; if (od) od->GetDefaultView(getter_AddRefs(view));
  nsCOMPtr<nsIDOMNode> odn = do_QueryInterface(od);
  bool inDoc = false; if (odn && view) odn->Contains(hn, &inDoc);
  bool ro = false, dis = false;
  nsCOMPtr<nsIDOMHTMLInputElement> in = do_QueryInterface(held);
  nsCOMPtr<nsIDOMHTMLTextAreaElement> ta = do_QueryInterface(held);
  if (in) { in->GetReadOnly(&ro); in->GetDisabled(&dis); }
  else if (ta) { ta->GetReadOnly(&ro); ta->GetDisabled(&dis); }
  nsCOMPtr<nsIDOMHTMLElement> he = do_QueryInterface(held);
  if (!inDoc || !he || ro || dis || !edIsEditable(held)) {
    mChrome->mHeldEditable = nullptr;
    fprintf(stderr, "[jihad-bs] insert: the field the hold was on is gone or takes no edits now, nothing focused\n");
    return;
  }
  // the top document's own field or a frame's
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  nsCOMPtr<nsIContentViewer> cv; if (ds) ds->GetContentViewer(getter_AddRefs(cv));
  nsCOMPtr<nsIDOMDocument> top; if (cv) cv->GetDOMDocument(getter_AddRefs(top));
  ActivateContent(mChrome->mBrowser);   // as a tap does first (ClickAt): another card's browser may be the active one
  he->Focus();
  if (!mChrome) return;                 // the page's focus handler may have ended the page
  nsCOMPtr<nsIFocusManager> fm = do_GetService("@mozilla.org/focus-manager;1");
  nsCOMPtr<nsIDOMElement> foc; if (fm) fm->GetFocusedElement(getter_AddRefs(foc));
  foc = edHostControl(foc);
  const bool took = foc == held;
  if (took) {
    // the focus listener has taken a text control of the top document; an editor and a frame's field are taken here
    if (!mChrome->mFocusedEditable) mChrome->mFocusedEditable = held;
    // the caret's window is the top one: asked of a frame's field it would take the focus off the frame (H-003)
    if (od == top) ActivateEditorCaret();
    // and the keyboard, as a tap on the field raises it (the pump says so to the card)
    mEditorFocused = true; mEditorFieldType = 0; mEditorFocusDirty = true;
  } else {
    mChrome->mHeldEditable = nullptr;
  }
  fprintf(stderr, "[jihad-bs] insert: the field the hold was on, %s\n", took ? "focused again" : "the focus not taken");
}

bool GoannaRenderPage::EditableAt(int x, int y, bool* isFocused, bool* readOnly) {
  if (isFocused) *isFocused = false;
  if (readOnly) *readOnly = false;
  if (!mChrome || !mChrome->mBrowser) return false;
  mChrome->mEditableAt = nullptr;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return false;
  nsCOMPtr<nsIDOMElement> el = engine_calls::ElementAt(u, (float)x, (float)y);
  // A field in a frame (T-654): the element at the point is the <iframe>, and the field is in
  // the frame's own document. Follow the frames down, the point taken into each one's window,
  // as jihadPageCommands.js's deepPoint does (a frame under a CSS transform is not followed right).
  float fx = (float)x, fy = (float)y;
  nsCOMPtr<nsIDOMWindowUtils> cur = u;
  for (int depth = 0; el && depth < 8; ++depth) {
    nsCOMPtr<nsIDocShell> fds = jihadFrameDocShell(el);
    nsCOMPtr<nsIInterfaceRequestor> dsr = do_QueryInterface(fds);
    nsCOMPtr<mozIDOMWindowProxy> fw;
    if (dsr) dsr->GetInterface(NS_GET_IID(mozIDOMWindowProxy), getter_AddRefs(fw));
    nsCOMPtr<nsIInterfaceRequestor> ir = do_QueryInterface(fw);
    nsCOMPtr<nsIDOMWindowUtils> fu;
    if (ir) ir->GetInterface(NS_GET_IID(nsIDOMWindowUtils), getter_AddRefs(fu));
    if (!fu) break;
    nsCOMPtr<nsIDOMClientRect> r; el->GetBoundingClientRect(getter_AddRefs(r));
    float left = 0, top = 0; if (r) { r->GetLeft(&left); r->GetTop(&top); }
    int32_t cl = 0, ct = 0; el->GetClientLeft(&cl); el->GetClientTop(&ct);
    // past the frame element's border and its padding, as deepPoint does
    nsAutoString pl, pt;
    cur->GetVisitedDependentComputedStyle(el, EmptyString(), NS_LITERAL_STRING("padding-left"), pl);
    cur->GetVisitedDependentComputedStyle(el, EmptyString(), NS_LITERAL_STRING("padding-top"), pt);
    fx -= left + (float)cl + (float)atof(NS_ConvertUTF16toUTF8(pl).get());
    fy -= top + (float)ct + (float)atof(NS_ConvertUTF16toUTF8(pt).get());
    el = engine_calls::ElementAt(fu, fx, fy);
    cur = fu;
  }
  if (!el) return false;
  // The press lands on the anonymous text inside an <input>; its host is the control.
  nsCOMPtr<nsIDOMElement> host = edHostControl(el);
  // contentEditable is inherited: a press on a <b> inside an editable <div> is editable.
  nsCOMPtr<nsIDOMNode> node = do_QueryInterface(host);
  for (int depth = 0; node && depth < 64; ++depth) {
    nsCOMPtr<nsIDOMElement> e = do_QueryInterface(node);
    if (e && edIsEditable(e)) {
      // A control that refuses edits is still a text control: its text can be selected and
      // copied only through it (the window's selection never sees a control's own), so it
      // stays on the field path, and the card is told it takes no Paste or Cut.
      bool ro = false, dis = false;
      nsCOMPtr<nsIDOMHTMLInputElement> in = do_QueryInterface(e);
      nsCOMPtr<nsIDOMHTMLTextAreaElement> ta = do_QueryInterface(e);
      if (in) { in->GetReadOnly(&ro); in->GetDisabled(&dis); }
      else if (ta) { ta->GetReadOnly(&ro); ta->GetDisabled(&dis); }
      if (readOnly) *readOnly = ro || dis;
      if (isFocused) *isFocused = (mChrome->mFocusedEditable == e);
      // What is kept for KeepHeldEditable is the editing host: inside a contentEditable only its root takes the
      // focus (a hold on a paragraph of an editor would keep an element Focus() does nothing on: the review of
      // 2026-11-30, H-002).
      nsCOMPtr<nsIDOMElement> root = e;
      for (int up = 0; up < 64; ++up) {
        nsCOMPtr<nsIDOMNode> rn = do_QueryInterface(root), pn; if (rn) rn->GetParentNode(getter_AddRefs(pn));
        nsCOMPtr<nsIDOMHTMLElement> ph = do_QueryInterface(pn);
        bool pe = false; if (ph) ph->GetIsContentEditable(&pe);
        if (!pe) break;
        root = do_QueryInterface(pn);
      }
      mChrome->mEditableAt = (ro || dis) ? nullptr : do_GetWeakReference(root);
      return true;
    }
    nsCOMPtr<nsIDOMNode> p; node->GetParentNode(getter_AddRefs(p)); node = p;
  }
  return false;
}

// Serialize a dropdown <select>'s options to the JSON the card popup consumes, and hold a
// reference to the element so a later popupMenuSelect can apply the choice. Returns false
// (fall back to a normal click) if the select is empty or the DOM read fails.
bool GoannaRenderPage::BuildSelectPopup(nsIDOMHTMLSelectElement* aSelect) {
  if (!aSelect) return false;
  // Dedup: a single physical tap reaches ClickAt TWICE (the raw pen down/up pair delivers a
  // click, then the gesture single-tap delivers another), so without this each tap opened
  // two card popups and they dismissed each other (device 2026-08-03: every tap returned -1).
  // Suppress a second popup for the SAME element within a short window.
  int64_t now = jihadInputNowMs();
  if (aSelect == mSelectPopupEl && (now - mSelectPopupMs) < 700) return false;
  mSelectPopupMs = now;
  nsCOMPtr<nsIDOMHTMLOptionsCollection> opts;
  aSelect->GetOptions(getter_AddRefs(opts));
  if (!opts) return false;
  uint32_t len = 0; opts->GetLength(&len);
  if (len == 0) return false;
  int32_t selIdx = -1; aSelect->GetSelectedIndex(&selIdx);
  // The JSON shape is CONTRACT, not ours to invent: the card side is the stock
  // enyo.WebView.createSelectPopup, which reads items[].text / items[].isEnabled
  // (isis BrowserComboBox.cpp createJSONItem — text/isEnabled/isSeparator/isLabel
  // + top-level selectedIdx). Our first cut wrote label/enabled/selected and the
  // framework built a list of undefined captions — the "empty popup" of
  // impl-select-popup-2026-08-03.md.
  std::string json = "{\"items\":[";
  for (uint32_t i = 0; i < len; ++i) {
    nsCOMPtr<nsIDOMNode> node; opts->Item(i, getter_AddRefs(node));
    nsCOMPtr<nsIDOMHTMLOptionElement> opt = do_QueryInterface(node);
    nsAutoString label; bool odis = false;
    if (opt) {
      opt->GetLabel(label);                       // label attr, or the text if unset...
      if (label.IsEmpty()) opt->GetText(label);   // ...which is the common case
      opt->GetDisabled(&odis);
    }
    if (i) json += ",";
    json += "{\"text\":\"";
    jihadJsonEscape(label, &json, 200);
    json += "\",\"isEnabled\":";
    json += odis ? "false" : "true";
    // nsIDOMHTMLOptionsCollection yields <option>s only, so neither shows up here;
    // emitted anyway because the isis file always carries them.
    json += ",\"isSeparator\":false,\"isLabel\":false}";
  }
  json += "],\"selectedIdx\":" + std::to_string((int)selIdx);
  // ADDITIVE to the isis shape (the framework's enyo.json.parse ignores unknown keys):
  // the <select>'s rect in CARD/plugin px, so the card can anchor the popup under the
  // box instead of screen-centre. The stock anchor path (enyo.WebView._selectRect via
  // click info) is dead in this embedding — BasicWebView publishes no onClick — so the
  // daemon, which owns the element, ships the geometry. Mapping is the exact inverse of
  // BrowserPageGoanna::docToViewport: at z~1 card px == client-rect px (scroll already
  // excluded by GetBoundingClientRect); zoomed, engine scroll parks at 0 and the visual-
  // viewport pan carries the offset, so card = (client + pan) * z.
  {
    nsCOMPtr<nsIDOMElement> el = do_QueryInterface(aSelect);
    nsCOMPtr<nsIDOMClientRect> r;
    if (el) el->GetBoundingClientRect(getter_AddRefs(r));
    if (r) {
      float fL = 0, fT = 0, fR = 0, fB = 0;
      r->GetLeft(&fL); r->GetTop(&fT); r->GetRight(&fR); r->GetBottom(&fB);
      double L = fL, T = fT, R = fR, B = fB;
      double z = (mRenderZoom >= 0.99 && mRenderZoom <= 1.01) ? 1.0
               : ((mRenderZoom >= 0.05 && mRenderZoom <= 20.0) ? mRenderZoom : 1.0);
      if (z != 1.0) { L = (L + mPanX) * z; R = (R + mPanX) * z;
                      T = (T + mPanY) * z; B = (B + mPanY) * z; }
      json += ",\"rect\":{\"left\":"   + std::to_string((int)(L + 0.5)) +
              ",\"top\":"    + std::to_string((int)(T + 0.5)) +
              ",\"right\":"  + std::to_string((int)(R + 0.5)) +
              ",\"bottom\":" + std::to_string((int)(B + 0.5)) + "}";
    }
  }
  json += "}";
  mSelectPopupJson = json;
  mSelectPopupPending = true;
  SetSelectPopupEl(aSelect);                       // held (AddRef'd) until popupMenuSelect / nav
  // Process-global like isis's BrowserComboBox idSeq (static int): a per-page counter
  // restarts at 0 when the daemon rebuilds the page (e.g. the card's auto-reconnect),
  // and the framework CACHES popups by id — a reused id reopens the stale cached list
  // and replies with an index into it (Opus review #7).
  static unsigned sSelectPopupSeq = 0;
  mSelectPopupId = std::string("sel") + std::to_string(++sSelectPopupSeq);
  return true;
}

// Strong-ref swap for the held <select> (the header keeps XPCOM types opaque, so no nsCOMPtr).
void GoannaRenderPage::SetSelectPopupEl(nsIDOMHTMLSelectElement* el) {
  if (el == mSelectPopupEl) return;
  if (el) el->AddRef();
  if (mSelectPopupEl) mSelectPopupEl->Release();
  mSelectPopupEl = el;
}

bool GoannaRenderPage::TakeSelectPopup(std::string* json, std::string* id) {
  if (!mSelectPopupPending) return false;
  mSelectPopupPending = false;
  if (json) *json = mSelectPopupJson;
  if (id)   *id   = mSelectPopupId;
  return true;
}

void GoannaRenderPage::ApplySelectPopup(const char* id, int idx) {
  // Ignore a stale reply (a newer popup, or the page navigated and dropped the element).
  if (!mSelectPopupEl || !id || mSelectPopupId != id) return;
  // The card's PopupList is NOT disabled-aware (its listSetupRow never reads the
  // `disabled` flag), and page JS can rewrite the option list while the popup is
  // up — so the daemon is the ONLY enforcement point (Opus review #1/#2/#3/#4):
  // refuse out-of-range indexes, options disabled directly or via an enclosing
  // disabled <optgroup>, and no-op picks (re-selecting the current option must
  // not fire change — real browsers don't).
  bool apply = false;
  if (idx >= 0) {
    nsCOMPtr<nsIDOMHTMLOptionsCollection> opts;
    mSelectPopupEl->GetOptions(getter_AddRefs(opts));
    uint32_t len = 0; if (opts) opts->GetLength(&len);
    int32_t cur = -1; mSelectPopupEl->GetSelectedIndex(&cur);
    if (opts && (uint32_t)idx < len && idx != cur) {
      nsCOMPtr<nsIDOMNode> node; opts->Item((uint32_t)idx, getter_AddRefs(node));
      nsCOMPtr<nsIDOMHTMLOptionElement> opt = do_QueryInterface(node);
      bool dis = false; if (opt) opt->GetDisabled(&dis);
      if (opt && !dis && node) {          // walk to the <select>: a disabled <optgroup> disables its options
        nsCOMPtr<nsIDOMNode> up; node->GetParentNode(getter_AddRefs(up));
        for (int hop = 0; !dis && up && hop < 4; ++hop) {
          if (SameCOMIdentity(up, mSelectPopupEl)) break;
          nsCOMPtr<nsIDOMHTMLOptGroupElement> og = do_QueryInterface(up);
          if (og) og->GetDisabled(&dis);
          nsCOMPtr<nsIDOMNode> next; up->GetParentNode(getter_AddRefs(next)); up = next;
        }
      }
      apply = opt && !dis;
    }
    if (!apply) fprintf(stderr, "[jihad-bs] popupMenuSelect idx=%d refused (len=%u cur=%d)\n",
                        idx, len, (int)cur);
  }
  if (apply) {
    mSelectPopupEl->SetSelectedIndex(idx);
    // Fire input+change so page JS (framework onChange) reacts, exactly as a real pick would.
    // Same dispatch pattern as FlushPendingInputEvent (bubbling, non-trusted DOM Event).
    nsCOMPtr<nsIDOMNode> node = do_QueryInterface(mSelectPopupEl);
    nsCOMPtr<nsIDOMEventTarget> tgt = do_QueryInterface(mSelectPopupEl);
    nsCOMPtr<nsIDOMDocument> doc; if (node) node->GetOwnerDocument(getter_AddRefs(doc));
    if (doc && tgt) {
      const char* kEvents[] = { "input", "change" };
      for (const char* name : kEvents) {
        nsCOMPtr<nsIDOMEvent> ev;
        doc->CreateEvent(NS_LITERAL_STRING("Event"), getter_AddRefs(ev));
        if (!ev) continue;
        ev->InitEvent(NS_ConvertUTF8toUTF16(name), true, false);
        bool dummy = false; tgt->DispatchEvent(ev, &dummy);
      }
    }
  }
  SetSelectPopupEl(nullptr);
}

// Draw any open XUL popup over a buffer the caller has already painted. docX/docY are
// the document CSS coords of its top-left and zoom the scale it was rendered at, so the
// popup lands with the same transform as the content under it. 0 = nothing was open,
// which is the normal case and costs one popup-manager query.
bool GoannaRenderPage::PopupHover(int x, int y) {
  // Highlight the row under the finger: a mousemove into the popup is what makes XUL set
  // _moz-menuactive on the item, which is both the rollover feedback and the "what would
  // I pick" indicator. Returns true if the point was inside a popup.
  if (!jihad_offscreen_popup_mouse) return false;
  double cssX = x, cssY = y;
  double Z = (mRenderZoom >= 0.05 && mRenderZoom <= 20.0) ? mRenderZoom : 1.0;
  if (Z != 1.0) { cssX = x + mPanX; cssY = y + mPanY; }   // viewport CSS -> document CSS (see ClickAt)
  return jihad_offscreen_popup_mouse(0, cssX, cssY);
}

bool GoannaRenderPage::PopupActivate(int x, int y) {
  // Commit the row under the finger (lift after a drag = pick, like a desktop menu drag).
  if (!jihad_offscreen_popup_mouse) return false;
  double cssX = x, cssY = y;
  double Z = (mRenderZoom >= 0.05 && mRenderZoom <= 20.0) ? mRenderZoom : 1.0;
  if (Z != 1.0) { cssX = x + mPanX; cssY = y + mPanY; }   // viewport CSS -> document CSS (see ClickAt)
  if (!jihad_offscreen_popup_mouse(0, cssX, cssY)) return false;   // outside every popup
  jihad_offscreen_popup_mouse(1, cssX, cssY);
  jihad_offscreen_popup_mouse(2, cssX, cssY);
  mPopupOpenMs = 0;
  return true;
}

bool GoannaRenderPage::PopupsOpen() const {
  return jihad_offscreen_popup_count && jihad_offscreen_popup_count() > 0;
}

int GoannaRenderPage::CompositePopups(unsigned char* dst, int stride, int w, int h,
                                      double docX, double docY, double zoom) {
  if (!mOffscreen || !dst || w <= 0 || h <= 0) return 0;
  if (!jihad_offscreen_composite_popups) return 0;   // old libxul: weak symbol absent
  return jihad_offscreen_composite_popups(mWidget, dst, stride, w, h, docX, docY, zoom);
}

bool GoannaRenderPage::SetGpuViewport(double zoom) {
  if (!mGpu || !mChrome || !mChrome->mBrowser || zoom <= 0.0) return false;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  if (!u) return false;
  const float z = (float)zoom;
  // The zoom is the COMPOSITOR's: a world transform on the layer tree (the engine's
  // SetResolutionAndScaleTo and SetScrollPositionClampingScrollPortSize each turned the frame
  // black on this path, 2026-10-17 round 9 — before the y-flip and intermediate-surface fixes;
  // not retried since). The residual visual offset is 0 until the pinch-in
  // pan past the layout viewport is wired (the engine scroll reaches everything at z <= 1).
  SetGpuView(zoom, 0.0, 0.0);
  // A displayport of a viewport up and down (screen px): a scroll inside it is an empty
  // transaction plus a composite. JIHAD_GPU_NO_DP skips it for a device A/B.
  static const bool sNoDp = getenv("JIHAD_GPU_NO_DP") != nullptr;
  nsresult r3 = NS_ERROR_FAILURE;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  nsCOMPtr<nsIContentViewer> cv; if (ds) ds->GetContentViewer(getter_AddRefs(cv));
  nsCOMPtr<nsIDOMDocument> doc; if (cv) cv->GetDOMDocument(getter_AddRefs(doc));
  nsCOMPtr<nsIDOMElement> root; if (doc) doc->GetDocumentElement(getter_AddRefs(root));
  // The displayport: from layout itself when the export is there. The window-utils call failed
  // on every round before 2026-10-18 (r3 = NS_ERROR_FAILURE, logged and never read; whether the
  // utils' window had no pres shell at the time or `root` was null was not established) and the
  // compositor-side scroll had nothing painted beyond the viewport. The caller retries until it
  // takes (a new document may have no pres shell yet).
  int dp = -1;
  // Margins (screen px), round 126: JIHAD_GPU_DP_Y heights up and down (default 0.5) and
  // JIHAD_GPU_DP_X widths sideways (default 0, half a width when zoomed in past the fit). The
  // daemon moves the engine's scroll at JIHAD_GPU_ANCHOR heights from the anchor (0.25 by default),
  // so a pan keeps a quarter height of painted rows in hand. 1.25 heights and half a width (rounds
  // 110-125) painted ~95 tiles on an image-heavy page at a fit zoom of 0.69: each tile upload waits
  // behind the GPU on this chip, and one composite took 300 ms (en.m.wikipedia.org, round 126).
  // round 131: in CSS px of what the card SHOWS (its size over the zoom): the slack above and below
  // is the anchor distance (JIHAD_GPU_ANCHOR, 0.25 heights) plus JIHAD_GPU_DP_Y (0.25 heights);
  // sideways JIHAD_GPU_DP_X widths (0, half a width when zoomed in); layout adds what is shown
  // beyond the scroll port (jihad_layout_set_displayport)
  // T-541: a height of displayport each way at rest (the anchor's 0.25 + 0.75). With 0.25 (half a
  // height) a fast flick on an image-heavy page landed past the painted rows and showed grey for
  // up to a second (about:personas by finger, 2026-10-25); with 0.75 the same flicks landed on
  // painted rows, and desktop Wikipedia's flicks cost the same (A/B: 80 vs 74 express frames over
  // the same five flicks, the main lane 5-8 fps either way).
  static const float sDpY = getenv("JIHAD_GPU_DP_Y") ? (float)atof(getenv("JIHAD_GPU_DP_Y")) : 0.75f;
  static const float sDpX = getenv("JIHAD_GPU_DP_X") ? (float)atof(getenv("JIHAD_GPU_DP_X")) : -1.0f;
  static const float sAnchorY = getenv("JIHAD_GPU_ANCHOR") ? (float)atof(getenv("JIHAD_GPU_ANCHOR")) : 0.25f;
  const float visW = (float)mWidth / z, visH = (float)mHeight / z;
  const float dpX = sDpX >= 0.0f ? sDpX : (zoom > 1.01 ? 0.5f : 0.0f);
  const float mx = visW * dpX, my = visH * (sAnchorY + sDpY);
  // T-524: the resolution FIRST. jihad_layout_set_displayport2 scales the displayport's base and
  // margins by the pres shell's resolution (Gecko divides the sum by it), so the displayport must be
  // computed with the resolution the paint will use; set after it, a zoom from 2.33 to 2.8 left a base
  // scaled by 2.33 and divided by 2.8, the card's right third white again (the emulated finger's pinch).
  // T-504: zoomed in, the layers painted at the zoom's resolution. The pres shell's resolution
  // without its scale-to (layout adds a post-scale of 1/resolution, the frame's geometry is
  // unchanged): with the compositor's world transform at the same zoom, a tile's pixels land one to
  // one on the card's, so zoomed-in text is as sharp as the software path's instead of a 1x paint
  // magnified (desktop Wikipedia at 2.2, rounds 175-176). Layout, scrolling and events are
  // untouched (the resolution scales them only with scale-to). The engine repaints every layer at
  // the new resolution; the old tiles stay on the card until that paint's transaction replaces
  // them. Not below 1.1: a fit zoom's resolution (0.69) paints fewer pixels but resamples every
  // image and glyph on the CPU, and the scripted pan of desktop Wikipedia at its fit zoom lost
  // 3-5 fps to the dearer anchor paints (round 183); a 1x paint scaled down on the GPU is the
  // faster. JIHAD_GPU_NO_RES=1 keeps the 1x paint at every zoom.
  static const bool sNoRes = getenv("JIHAD_GPU_NO_RES") != nullptr;
  if (!sNoRes) {
    const float res = GpuResolutionFor(zoom);
    float cur = 1.0f;
    if (NS_SUCCEEDED(u->GetResolution(&cur)) && fabsf(cur - res) > 0.0005f) {
      const nsresult rr = u->SetResolution(res);
      static int sResLogged = 0;
      if (sResLogged++ < 20)
        JIHAD_GPU_LOG("[jihad-gpu] resolution %.4f -> %.4f (%s)\n", cur, res, NS_SUCCEEDED(rr) ? "set" : "FAILED");
    }
  }
  // T-503: before the first pan (and at every zoom), a displayport of just what the card shows:
  // at a fit zoom below 1 the card shows more of the page than the engine's scroll port (986 CSS
  // px of rows against 942 on news.ycombinator.com), and that strip was never painted until a pan
  // set the displayport; frames built meanwhile kept it blank, and a zoom out left grey areas
  // T-527: while a zoom's first paint at its resolution is made, what the card shows and no margins
  const bool margins = mGpuDpWanted && !mGpuDpCritical;
  if (!sNoDp) {
    const float smx = margins ? mx : ((mGpuDpWanted && mGpuDpCritical && getenv("JIHAD_GPU_CRIT_MARGIN")) ? (float)atof(getenv("JIHAD_GPU_CRIT_MARGIN")) : 0.0f), smy = margins ? my : 0.0f;
    // T-541: a fling lands past the symmetric margin, and what it uncovers stays grey until the
    // main thread paints it (about:personas by finger, 2026-10-25: a whole grey card once, the
    // lower 40% once, a white band after a flick up). While the card streams a fast scroll the
    // daemon adds a lead in the direction of travel, up to 1.5 heights (BrowserPageGoanna's
    // velocity); the margin against the motion stays what it was.
    // JIHAD_GPU_CRIT_MARGIN=<CSS px>: a margin all round for the critical displayport (device rounds)
    static const float sCritM = getenv("JIHAD_GPU_CRIT_MARGIN") ? (float)atof(getenv("JIHAD_GPU_CRIT_MARGIN")) : 0.0f;
    const float cm = (mGpuDpWanted && mGpuDpCritical) ? sCritM : 0.0f;
    const float smyT = margins ? my + visH * mGpuLeadUp : cm;
    const float smyB = margins ? my + visH * mGpuLeadDown : cm;
    if (jihad_layout_set_displayport2 && ds) dp = jihad_layout_set_displayport2(ds, visW, visH, (float)mGpuShiftX, (float)mGpuShiftY, smx, smyT, smyB);
    else if (jihad_layout_set_displayport && ds) dp = jihad_layout_set_displayport(ds, visW, visH, smx, smyT > smyB ? smyT : smyB, smyT > smyB ? smyT : smyB);
    else if (root && margins) { r3 = u->SetDisplayPortMarginsForElement(mx, my, mx, my, root, 0); dp = NS_SUCCEEDED(r3) ? 0 : 9; }
  }
  const bool ok = dp == 0;
  static int sLogged = 0;
  if (ok != mGpuDpOk || sLogged < 6) {
    ++sLogged;
    JIHAD_GPU_LOG("[jihad-gpu] viewport: scale %.4f (%s), displayport %s (code %d, %s, margins %dx%d CSS px, shift %.0f,%.0f)\n",
            z, jihad_offscreen_set_view ? "compositor" : "no export", ok ? "set" : "NOT set", dp,
            margins ? "panning" : (mGpuDpCritical ? "what the card shows, a zoom's first paint" : "what the card shows"),
            margins ? (int)mx : 0, margins ? (int)my : 0,
            mGpuShiftX, mGpuShiftY);
  }
  mGpuDpOk = ok;
  return true;
}

// The pres shell's resolution at a zoom on the GPU path (SetGpuViewport's rule): the zoom above 1.1,
// at most 8; JIHAD_GPU_RES_MAX=<r> stops it at r, the world transform magnifying the rest (T-524's
// bisection of the frame losing its right side above a zoom of ~2 on desktop Wikipedia).
// T-505 item 4 (2026-11-04, the owner's choice (b)): JIHAD_GPU_RES_ZOOM=1 paints the layers at the zoom's
// resolution below 1.1 too (a zoom within 1 % of 1 at 1), so a tile's pixels land one to one on the frame
// at every settled zoom: the band frames are then a copy of the tiles on the CPU (the engine's
// JIHAD_GPU_CPU_BANDS), and a fit zoom's paints cover fewer pixels (0.47x at 0.69). The price: a full
// repaint of the view at each settled zoom (SetGpuViewport sets the resolution; the critical displayport
// first), and the fit zoom's text and images resampled by the paint rather than the GPU (round 183's
// 3-5 fps on the scripted pan, measured when every frame was read back from the GPU).
float GoannaRenderPage::GpuResolutionFor(double zoom) {
  static const float sResMax = getenv("JIHAD_GPU_RES_MAX") ? (float)atof(getenv("JIHAD_GPU_RES_MAX")) : 0.0f;
  static const bool sResZoom = getenv("JIHAD_GPU_RES_ZOOM") && atoi(getenv("JIHAD_GPU_RES_ZOOM")) != 0;
  const float z = (float)zoom;
  float res = z > 1.1f ? (z > 8.0f ? 8.0f : z) : 1.0f;
  if (sResZoom && z <= 1.1f && fabsf(z - 1.0f) > 0.01f) res = z < 0.1f ? 0.1f : z;
  if (sResMax > 0.0f && res > sResMax) res = sResMax;
  return res;
}

float GoannaRenderPage::GpuResolutionNow() {
  if (!mChrome || !mChrome->mBrowser) return 1.0f;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  float cur = 1.0f;
  return (u && NS_SUCCEEDED(u->GetResolution(&cur)) && cur > 0.0f) ? cur : 1.0f;
}

bool GoannaRenderPage::GpuResolutionChanges(double zoom) {
  if (!mGpu || !mChrome || !mChrome->mBrowser || zoom <= 0.0 || getenv("JIHAD_GPU_NO_RES")) return false;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  float cur = 1.0f;
  return u && NS_SUCCEEDED(u->GetResolution(&cur)) && fabsf(cur - GpuResolutionFor(zoom)) > 0.0005f;
}

bool GoannaRenderPage::GpuRootless() {
  // a XUL document: the engine never gives one a root scroll frame (nsCSSFrameConstructor: "XUL
  // documents should never be scrollable"); nsIPresShell::GetRootScrollFrame is not exported
  nsCOMPtr<nsIDOMDocument> doc = ShownDocument(mChrome);
  nsCOMPtr<nsIDOMXULDocument> xul = do_QueryInterface(doc);
  return xul != nullptr;
}

int GoannaRenderPage::XulContentHeight() {
  nsCOMPtr<nsIDOMDocument> doc = ShownDocument(mChrome);
  nsCOMPtr<nsIDOMXULDocument> xul = do_QueryInterface(doc);
  if (!xul) return -1;
  nsCOMPtr<nsIDOMElement> root;
  doc->GetDocumentElement(getter_AddRefs(root));
  if (!root) return -1;
  nsAutoString v;
  root->GetAttribute(NS_LITERAL_STRING("jihad-content-height"), v);
  if (v.IsEmpty()) return -1;
  nsresult rv = NS_OK;
  const int32_t h = v.ToInteger(&rv);
  return (NS_SUCCEEDED(rv) && h >= 0 && h <= 8192) ? h : -1;
}

bool GoannaRenderPage::GetEngineScroll(int* x, int* y) {
  if (!mChrome || !mChrome->mBrowser) return false;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  int32_t sx = 0, sy = 0;
  if (!u || NS_FAILED(u->GetScrollXY(false, &sx, &sy))) return false;
  if (x) *x = sx; if (y) *y = sy;
  return true;
}

bool GoannaRenderPage::SetGpuScroll(double x, double y, bool valid) {
  if (!mGpu || !jihad_offscreen_set_scroll || !mWidget) return false;
  jihad_offscreen_set_scroll(mWidget, x, y, valid ? 1 : 0);
  return true;
}

void GoannaRenderPage::SetGpuView(double zoom, double offX, double offY) {
  static const bool sNoWorld = getenv("JIHAD_GPU_NO_WORLD") != nullptr;   // device bisection
  static int sLogged = 0;
  if (sLogged++ < 12) JIHAD_GPU_LOG("[jihad-gpu] view: scale %.4f offset %.1f,%.1f%s\n", zoom, offX, offY, sNoWorld ? " (not sent)" : "");
  if (!sNoWorld && mGpu && jihad_offscreen_set_view && mWidget) jihad_offscreen_set_view(mWidget, zoom, offX, offY);
}

uint32_t GoannaRenderPage::CompositorSeq() const {
  return (mGpu && jihad_offscreen_compositor_seq && mWidget) ? jihad_offscreen_compositor_seq(mWidget) : 0;
}

bool GoannaRenderPage::RenderRegion(unsigned char* dst, int stride, int w, int h,
                                    double docX, double docY, double zoom) {
  if (!mOffscreen || !dst || w <= 0 || h <= 0) return false;
  if (mGpu) return false;   // T-502: the spike composes the viewport only (ReadPixels)
  if (!jihad_offscreen_render_region) return false;   // old libxul: weak symbol absent
  if (!mChrome || !mChrome->mBrowser) return false;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return false;
  return jihad_offscreen_render_region(mWidget, ds, zoom, docX, docY, dst, stride, w, h);
}

bool GoannaRenderPage::CompositorAnimating() {
  return mGpu && mWidget && jihad_offscreen_compositor_animating && jihad_offscreen_compositor_animating(mWidget) != 0;
}

void GoannaRenderPage::PluginLaneSet(int mode, const unsigned char* rows, int stride) {
  if (jihad_plugin_lane_set) jihad_plugin_lane_set(mode, rows, stride);
}

int GoannaRenderPage::PluginLaneProof(int* x, int* y, int* w, int* h) {
  if (!jihad_plugin_lane_proof || !mChrome || !mChrome->mBrowser) return 0;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  return ds ? jihad_plugin_lane_proof(ds, x, y, w, h) : 0;
}

bool GoannaRenderPage::PopupsOpen() {
  return jihad_offscreen_popups_open && jihad_offscreen_popups_open() > 0;
}

bool GoannaRenderPage::PluginLaneInfo(int* w, int* h) {
  // The whole set or no lane: without the proof, the silence or the animation's word it is not safe
  if (!jihad_plugin_lane_copy || !jihad_plugin_lane_proof || !jihad_plugin_lane_set ||
      !jihad_offscreen_compositor_animating || !jihad_offscreen_popups_open) return false;
  return jihad_plugin_lane_copy(nullptr, 0, 0, 0, 0, 0, w, h) != 0;
}

int GoannaRenderPage::PluginLaneCopy(unsigned char* dst, int stride, int x, int y, int w, int h) {
  return jihad_plugin_lane_copy ? jihad_plugin_lane_copy(dst, stride, x, y, w, h, nullptr, nullptr) : 0;
}

uint64_t GoannaRenderPage::CurrentDocId() {
  if (!mChrome || !mChrome->mBrowser) return 0;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  uint64_t id = 0;
  if (u) u->GetCurrentInnerWindowID(&id);
  return id;
}

// T-502: a frame (or a band of one, rows [lo, hi)) just written into dst by the compositor
// thread: hand the rows to the other CPU/the adapter, keep the device rounds' dumps, and sample
// the nonblank count (every 8th pixel of every 8th row, scaled back up) the blank-frame rules use.
// T-502 round 133: the frame-dump counter (JIHAD_GPU_DUMP_EVERY) restarts when a scripted pan
// starts, so the dumps are mid-pan on a page that took long to load (jihad::GpuDumpRestart)
static long gJihadDumpFrameNo = 0, gJihadDumpCount = 0;
void GpuDumpRestart() { gJihadDumpFrameNo = 0; gJihadDumpCount = 0; }   // already inside namespace jihad

// T-517: the frame rows' cache clean only when a segment is mapped cached. The daemon attaches the
// segments write-through (the Palm kernel's shmat flag, as the adapter does): every store reaches
// memory, and the cacheflush syscall (a clean to the point of unification, meant for code) added
// nothing for the adapter's reader but 4 ms a frame on the thread that publishes (3.7 MB line by
// line). Both came in on 2026-10-17 for the white frames; JIHAD_GPU_CACHE_CLEAN=1 cleans anyway.
static std::atomic<int> gJihadShmMode{0};   // 0 not known yet, 1 every mapping write-through, 2 one cached
void SetShmWriteThrough(bool aWriteThrough) {
  if (!aWriteThrough) gJihadShmMode.store(2);
  else { int expect = 0; gJihadShmMode.compare_exchange_strong(expect, 1); }
}
static bool GpuCleanNeeded() {
  static const bool sForce = getenv("JIHAD_GPU_CACHE_CLEAN") != nullptr;
  return sForce || gJihadShmMode.load() != 1;
}

long GoannaRenderPage::GpuFrameDone(unsigned char* dst, int w, int h, long lo, long hi) {
  if (lo < 0) lo = 0;
  if (hi > h) hi = h;
#if defined(__arm__)
  if (hi > lo) {
    // The rows were written by the compositor thread (the driver's readback, a NEON swizzle)
    // and sit in that CPU's cache; the adapter reads the shared pages through its own mapping
    // (2026-10-17: a third process read white while this daemon's view had the page). Clean
    // the range to the point of unification: the ARM cacheflush syscall.
    if (GpuCleanNeeded()) {
      int64_t t0 = jihadInputNowMs();
      syscall(__ARM_NR_cacheflush, dst + (size_t)lo * w * 4, dst + (size_t)hi * w * 4, 0);
      static int sLogged = 0;
      const long ms = (long)(jihadInputNowMs() - t0);
      if (sLogged++ < 5 || ms >= 3) JIHAD_GPU_LOG("[jihad-gpu] cache clean of rows %ld..%ld: %ld ms\n", lo, hi, ms);
    }
  }
#endif
  // JIHAD_GPU_DUMP_EVERY=<n>: every nth published frame (counted here from 1), three at most,
  // each as raw BGRA at <JIHAD_GPU_DUMP>-<frame>; a scripted pan's frames, which no screenshot
  // shows (the card's own view does not move). One number: novacom mangles ':' and ','.
  {
    static const long sEvery = getenv("JIHAD_GPU_DUMP_EVERY") ? atol(getenv("JIHAD_GPU_DUMP_EVERY")) : 0;
    static const char* sBase = getenv("JIHAD_GPU_DUMP") ? getenv("JIHAD_GPU_DUMP") : "/tmp/frame.raw";
    long& sFrameNo = gJihadDumpFrameNo;
    long& sDumps = gJihadDumpCount;
    ++sFrameNo;
    if (sEvery > 0 && sDumps < 3 && (sFrameNo % sEvery) == 0) {
      char name[512]; snprintf(name, sizeof name, "%s-%ld", sBase, sFrameNo);
      FILE* f = fopen(name, "wb");
      if (f) { fwrite(dst, 1, (size_t)w * h * 4, f); fclose(f); ++sDumps; fprintf(stderr, "[jihad-gpu] frame %ld dumped: %s (%dx%d BGRA)\n", sFrameNo, name, w, h); }
      else fprintf(stderr, "[jihad-gpu] frame %ld dump failed: %s (%s)\n", sFrameNo, name, strerror(errno));
    }
  }
  // a device round's frame dump: JIHAD_GPU_DUMP=<path> writes the 5th frame as raw BGRA
  static const char* sDump = getenv("JIHAD_GPU_DUMP");
  static bool sDumped = false;
  if (sDump && !sDumped) {
    // the first frame with something non-white in it
    bool content = false;
    for (int y = 0; y < h && !content; y += 8)
      for (int x = 0; x < w; x += 8) { const unsigned char* o = dst + ((size_t)y * w + x) * 4; if (!(o[0] > 240 && o[1] > 240 && o[2] > 240)) { content = true; break; } }
    if (content) {
      sDumped = true;
      FILE* f = fopen(sDump, "wb");
      if (f) { fwrite(dst, 1, (size_t)w * h * 4, f); fclose(f); JIHAD_GPU_LOG("[jihad-gpu] frame dumped: %s (%dx%d BGRA, first with content)\n", sDump, w, h); }
    }
  }
  // JIHAD_GPU_DUMP_SEQ=<path>: the first 12 content frames, every 4th pixel, appended to one
  // file (181 KB a frame), with the content's row and column extent in the log, so a frame
  // that arrives flipped or shifted shows up as a sequence and not as one lucky dump.
  static const char* sSeq = getenv("JIHAD_GPU_DUMP_SEQ");
  static int sSeqLeft = sSeq ? 12 : 0;
  if (sSeqLeft > 0) {
    int rMin = -1, rMax = -1, cMin = w, cMax = -1;
    for (int y = 0; y < h; y += 4)
      for (int x = 0; x < w; x += 4) {
        const unsigned char* o = dst + ((size_t)y * w + x) * 4;
        if (!(o[0] > 240 && o[1] > 240 && o[2] > 240)) {
          if (rMin < 0) rMin = y;
          rMax = y; if (x < cMin) cMin = x; if (x > cMax) cMax = x;
        }
      }
    if (rMin >= 0) {
      sSeqLeft--;
      FILE* f = fopen(sSeq, "ab");
      if (f) {
        for (int y = 0; y < h; y += 4)
          for (int x = 0; x < w; x += 4) fwrite(dst + ((size_t)y * w + x) * 4, 1, 4, f);
        fclose(f);
      }
      JIHAD_GPU_LOG("[jihad-gpu] seq frame %d: content rows %d..%d cols %d..%d (of %dx%d) px(100,100)=%02x%02x%02x px(700,900)=%02x%02x%02x\n",
              12 - sSeqLeft, rMin, rMax, cMin, cMax, w, h,
              dst[((size_t)100 * w + 100) * 4 + 2], dst[((size_t)100 * w + 100) * 4 + 1], dst[((size_t)100 * w + 100) * 4],
              (h > 900 && w > 700) ? dst[((size_t)900 * w + 700) * 4 + 2] : 0, (h > 900 && w > 700) ? dst[((size_t)900 * w + 700) * 4 + 1] : 0, (h > 900 && w > 700) ? dst[((size_t)900 * w + 700) * 4] : 0);
    }
  }
  long nonblank = 0;
  for (int y = 0; y < h; y += 8) {
    const unsigned char* row = dst + (size_t)y * w * 4;
    for (int x = 0; x < w; x += 8) {
      const unsigned char* o = row + (size_t)x * 4;
      if (!(o[0] > 240 && o[1] > 240 && o[2] > 240)) ++nonblank;
    }
  }
  return nonblank * 64;
}

bool GoannaRenderPage::ComposeAsync() const {
  return mGpu && jihad_offscreen_compose_start && jihad_offscreen_compose_poll && jihad_offscreen_compose_forget;
}

uint32_t GoannaRenderPage::ComposeStart(unsigned char* dst, size_t dstBytes, long rowLo, long rowHi, long row2Lo, long row2Hi, long shift,
                                        const unsigned char* src, long srcY, bool engineShift, bool verify, long colX0, long colX1,
                                        bool windowMoved, bool contentOnly, unsigned char* partsDest, int partsCap,
                                        uint32_t partsHave, const uint32_t* partsHaveList, int nPartsHave) {
  if (!mOffscreen || !mWidget || !ComposeAsync()) return 0;
  const int w = mWidth, h = GpuFrameHeight();   // T-505: the frame's rows, overscan included
  if (w <= 0 || h <= 0 || dstBytes < (size_t)w * h * 4) return 0;
  if (!mChrome || !mChrome->mBrowser) return 0;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return 0;
  if (colX1 < 0) { colX0 = 0; colX1 = w; }   // whole rows
  // flag 4 (T-511): the column arguments are given, and the poll takes twelve ints back
  const int flags = (engineShift ? 1 : 0) | (verify ? 2 : 0) | 4 | (windowMoved ? 8 : 0) | (contentOnly && PartsReady() ? 128 : 0);
  if (contentOnly && PartsReady()) {   // T-505 (E2): with its parts pass; (per part) with the signatures held
    if (partsHaveList && nPartsHave >= 0)
      return jihad_offscreen_compose_start3(mWidget, ds, dst, w * 4, w, h, (int)rowLo, (int)rowHi, (int)row2Lo, (int)row2Hi, (int)shift,
                                            src, (int)srcY, flags, (int)colX0, (int)colX1, partsDest, partsDest ? partsCap : 0,
                                            partsHaveList, nPartsHave);
    return jihad_offscreen_compose_start2(mWidget, ds, dst, w * 4, w, h, (int)rowLo, (int)rowHi, (int)row2Lo, (int)row2Hi, (int)shift,
                                          src, (int)srcY, flags, (int)colX0, (int)colX1, partsDest, partsDest ? partsCap : 0, partsHave);
  }
  const uint32_t token = jihad_offscreen_compose_start(mWidget, ds, dst, w * 4, w, h, (int)rowLo, (int)rowHi, (int)row2Lo, (int)row2Hi, (int)shift, src, (int)srcY,
                                                       flags, (int)colX0, (int)colX1);
  return token;
}

// T-502: the cache clean of rows another thread wrote (GpuFrameDone does the first band, with its logging)
static void GpuCleanRows(unsigned char* dst, int w, int h, long lo, long hi) {
  if (lo < 0) lo = 0;
  if (hi > h) hi = h;
#if defined(__arm__)
  if (hi > lo && GpuCleanNeeded()) syscall(__ARM_NR_cacheflush, dst + (size_t)lo * w * 4, dst + (size_t)hi * w * 4, 0);
#else
  (void)dst; (void)w; (void)lo; (void)hi;
#endif
}

void GoannaRenderPage::CleanRows(unsigned char* dst, long lo, long hi) { GpuCleanRows(dst, mWidth, GpuFrameHeight(), lo, hi); }

// T-515: the frame's two halves on their own (the express lane: frames while the main thread is busy)
bool GoannaRenderPage::ExpressReady() const {
  return ComposeAsync() && jihad_offscreen_paint_layers && jihad_offscreen_compose_post && jihad_offscreen_compose_peek;
}

bool GoannaRenderPage::OverviewReady() const {
  return ExpressReady() && jihad_offscreen_overview_ok && jihad_offscreen_overview_ok() >= 1;
}

bool GoannaRenderPage::PartsReady() const {
  // T-505 (E2): the frame's parts pass in its own job; (per part) each rect's signature in the poll and the post with
  // the signatures held: an engine that answers 4 (the daemon keeps its pictures by part, so 3 is not enough)
  return ExpressReady() && jihad_offscreen_overview_ok && jihad_offscreen_overview_ok() >= 4 && jihad_offscreen_compose_poll2 &&
         jihad_offscreen_compose_post2 && jihad_offscreen_compose_start2 && jihad_offscreen_compose_post3 && jihad_offscreen_compose_start3;
}

int GoannaRenderPage::ComposePeek(uint32_t token) {
  return (mWidget && jihad_offscreen_compose_peek) ? jihad_offscreen_compose_peek(mWidget, token) : -1;
}

bool GoannaRenderPage::PaintLayers() {
  if (!ExpressReady() || !mWidget || !mChrome || !mChrome->mBrowser) return false;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  return ds && jihad_offscreen_paint_layers(mWidget, ds) != 0;
}

uint32_t GoannaRenderPage::ComposePost(unsigned char* dst, size_t dstBytes, int frameH, long rowLo, long rowHi, long row2Lo,
                                       long row2Hi, long shift, const unsigned char* src, long srcY, bool engineShift,
                                       const double* aView, long colX0, long colX1, bool windowMoved, bool verify,
                                       bool bandsOnly, bool overview, bool overviewParts, bool contentOnly,
                                       unsigned char* partsDest, int partsCap, uint32_t partsHave,
                                       const uint32_t* partsHaveList, int nPartsHave) {
  if (!ExpressReady() || !mWidget || !dst) return 0;
  const int w = mWidth;
  // T-504: a job that reads one band alone, from no base and with no shift, writes no row past it
  const long rows = (bandsOnly && row2Hi <= row2Lo && !shift && !src && rowHi > 0 && rowHi <= frameH) ? rowHi : frameH;
  if (w <= 0 || frameH <= 0 || dstBytes < (size_t)w * rows * 4) return 0;
  if (colX1 < 0) { colX0 = 0; colX1 = w; }   // whole rows
  if (contentOnly && PartsReady() && !overviewParts) {   // T-505 (E2): with its parts pass; (per part) with the signatures held
    if (partsHaveList && nPartsHave >= 0)
      return jihad_offscreen_compose_post3(mWidget, dst, w * 4, w, frameH, (int)rowLo, (int)rowHi, (int)row2Lo, (int)row2Hi,
                                           (int)shift, src, (int)srcY,
                                           (engineShift ? 1 : 0) | (verify ? 2 : 0) | 4 | (windowMoved ? 8 : 0) | (bandsOnly ? 16 : 0) | 128,
                                           aView ? 1 : 0,
                                           aView ? aView[0] : 1.0, aView ? aView[1] : 0.0, aView ? aView[2] : 0.0,
                                           aView ? aView[3] : 0.0, aView ? aView[4] : 0.0, aView ? 1 : 0, (int)colX0, (int)colX1,
                                           partsDest, partsDest ? partsCap : 0, partsHaveList, nPartsHave);
    return jihad_offscreen_compose_post2(mWidget, dst, w * 4, w, frameH, (int)rowLo, (int)rowHi, (int)row2Lo, (int)row2Hi,
                                         (int)shift, src, (int)srcY,
                                         (engineShift ? 1 : 0) | (verify ? 2 : 0) | 4 | (windowMoved ? 8 : 0) | (bandsOnly ? 16 : 0) | 128,
                                         aView ? 1 : 0,
                                         aView ? aView[0] : 1.0, aView ? aView[1] : 0.0, aView ? aView[2] : 0.0,
                                         aView ? aView[3] : 0.0, aView ? aView[4] : 0.0, aView ? 1 : 0, (int)colX0, (int)colX1,
                                         partsDest, partsDest ? partsCap : 0, partsHave);
  }
  return jihad_offscreen_compose_post(mWidget, dst, w * 4, w, frameH, (int)rowLo, (int)rowHi, (int)row2Lo, (int)row2Hi,
                                      (int)shift, src, (int)srcY,
                                      (engineShift ? 1 : 0) | (verify ? 2 : 0) | 4 | (windowMoved ? 8 : 0) | (bandsOnly ? 16 : 0) |
                                      (overview && jihad_offscreen_overview_ok ? 32 : 0) | (overviewParts && jihad_offscreen_overview_ok ? 64 : 0) |
                                      (contentOnly && PartsReady() ? 128 : 0),
                                      aView ? 1 : 0,
                                      aView ? aView[0] : 1.0, aView ? aView[1] : 0.0, aView ? aView[2] : 0.0,
                                      aView ? aView[3] : 0.0, aView ? aView[4] : 0.0, aView ? 1 : 0, (int)colX0, (int)colX1);
}

// T-509: the resolution back to 1 when the GPU path is given up
void GoannaRenderPage::ResetGpuResolution() {
  if (!mChrome || !mChrome->mBrowser) return;
  nsCOMPtr<nsIDOMWindowUtils> u = GetWindowUtils(mChrome->mBrowser);
  float cur = 1.0f;
  if (u && NS_SUCCEEDED(u->GetResolution(&cur)) && cur != 1.0f) u->SetResolution(1.0f);
}

// T-505: the root scroll frame's clip widened by the overscan (with a row of slack); every paint
// calls this, the engine compares
void GoannaRenderPage::SetGpuOverscan(int rows, double zoom) {
  if (!jihad_layout_set_overscan || !mChrome || !mChrome->mBrowser || zoom <= 0.0) return;
  nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
  if (!ds) return;
  const float css = rows > 0 ? (float)((rows + 1) / zoom) : 0.0f;
  const int r = jihad_layout_set_overscan(ds, css, css);
  static int sLogged = 0;
  static float sLast = -1.0f;
  if (css != sLast && sLogged++ < 12) {
    sLast = css;
    JIHAD_GPU_LOG("[jihad-gpu] overscan: %d card rows each side, the clip widened %.0f CSS px each way (code %d)\n", rows, css, r);
  }
}

int GoannaRenderPage::ComposePoll(uint32_t token, unsigned char* dst, ComposeResult* out) {
  if (!mWidget || !ComposeAsync()) return -1;
  int o[55] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1};   // T-511: o[10] stays -1 from an engine that reports rows only
  o[54] = -1;   // T-605: stays -1 from an engine that does not stamp its jobs with the tree
  int scrollOnly = 0;
  // T-505 (E2): 49 ints from an engine with the parts pass, 54 with each rect's signature, 55 with the job's tree
  // (it writes no more than asked)
  const int nOut = PartsReady() ? 55 : 29;
  const int r = jihad_offscreen_compose_poll2 ? jihad_offscreen_compose_poll2(mWidget, token, o, nOut, &scrollOnly)   // T-544
                                              : jihad_offscreen_compose_poll(mWidget, token, o, &scrollOnly);
  if (r == 0) return -2;   // pending
  auto takeCols = [&]() {
    if (!out) return;
    out->invXKnown = o[10] >= 0 && o[11] >= o[10];
    out->invX0 = out->invXKnown ? o[10] : 0; out->invX1 = out->invXKnown ? o[11] : 0;
  };
  if (r == 2) {             // composed, being read: its changed rows are known (round 116)
    if (out) { out->invLo = o[0]; out->invHi = o[1]; out->frameY = o[8]; out->frameYValid = o[9] != 0; }
    takeCols();
    return -3;
  }
  if (r < 0) return -1;
  if (out) {
    out->invLo = o[0]; out->invHi = o[1]; out->fixedLo = o[2]; out->fixedHi = o[3];
    out->readLo = o[4]; out->readHi = o[5]; out->read2Lo = o[6]; out->read2Hi = o[7];
    out->scrollOnly = scrollOnly != 0;
    out->frameY = o[8]; out->frameYValid = o[9] != 0;
    out->nStuck = (o[12] > 0 && o[12] <= 4) ? o[12] : 0;   // T-544
    out->partsGen = (uint32_t)o[29]; out->partsGenKnown = nOut >= 30;   // T-505
    out->treeSeqKnown = nOut >= 55 && o[54] != -1; out->treeSeq = (uint32_t)o[54];   // T-605
    if (nOut >= 49) {   // (E2)
      out->partsBytes = o[30]; out->partsFlags = o[31]; out->holdKnown = true;
      out->nHold = (o[32] > 0 && o[32] <= 4) ? o[32] : 0;
      for (int k = 0; k < out->nHold; k++)
        for (int c = 0; c < 4; c++) out->hold[k][c] = o[33 + 4 * k + c];
    }
    if (nOut >= 54) {   // (per part)
      for (int k = 0; k < 4; k++) out->partsSig[k] = (uint32_t)o[49 + k];
      out->partsRead = o[53]; out->partsSigKnown = true;
    }
    for (int k = 0; k < out->nStuck; k++)
      for (int c = 0; c < 4; c++) out->stuck[k][c] = o[13 + 4 * k + c];
  }
  takeCols();
  if (!dst) return 0;   // drained, not published
  // the rows written: the first band through the frame-done work (the cache clean, the dumps,
  // the sample), the second band's cache cleaned the same way
  long nb = GpuFrameDone(dst, mWidth, GpuFrameHeight(), o[4], o[5]);
  if (o[7] > o[6]) GpuCleanRows(dst, mWidth, GpuFrameHeight(), o[6], o[7]);
  // a partial read (bands of a frame whose other rows the daemon kept or shifted in place)
  // says nothing about the whole frame: never "blank"
  if (nb == 0 && (o[4] > 0 || o[5] < GpuFrameHeight())) nb = 1;
  return (int)nb;
}

void GoannaRenderPage::ComposeForget(uint32_t token) {
  // T-513 (review): not gated on the GPU path being on: a job forgotten after DisableGpu must still
  // reach the engine, which then writes nothing into its slot
  if (mWidget && token && jihad_offscreen_compose_forget) jihad_offscreen_compose_forget(mWidget, token);
}

long GoannaRenderPage::ReadPixels(unsigned char* dst, size_t dstBytes) {
  if (mOffscreen) {
    if (!mWidget) return -1;
    int w = mWidth, h = mHeight;
    if (w <= 0 || h <= 0) return -1;
    if (dstBytes < (size_t)w * h * 4) return -1;
    // Render the document into the widget's DrawTarget via the presShell (the widget
    // Paint() path does not paint embedded content into our offscreen widget -> black).
    bool composed = false;
    if (mChrome && mChrome->mBrowser) {
      nsCOMPtr<nsIDocShell> ds = GetDocShell(mChrome->mBrowser);
      if (ds && mGpu) {
        // T-502: the compositor's frame straight into dst (the layers are painted inside).
        if (!jihad_offscreen_compose(mWidget, ds, dst, w * 4, w, h)) return -1;
        return GpuFrameDone(dst, w, h, 0, h);
      } else if (ds) {
        // Flush layout BEFORE rendering. A paint triggered right after load-done (or any
        // time reflow is still pending) otherwise captures un-laid-out content -> a blank
        // frame, and the card stays black until a later resize/refocus forces a repaint
        // ("black until you back out of the card and return"). Flushing makes every paint
        // capture the current laid-out state.
        nsCOMPtr<nsIPresShell> ps = ds->GetPresShell();
        if (ps) ps->FlushPendingNotifications(Flush_Layout);
        // A failed render leaves the target as the white FillRect -> readback is all-white
        // and would be blitted as a blank frame. Treat it as "no frame" so the caller keeps
        // the last good frame instead (review #7 P2).
        if (!jihad_offscreen_render_document_v2(mWidget, ds, mRenderZoom, mPanX, mPanY)) return -1;
      }
    }
    // PuppetWidget's DrawTarget is B8G8R8A8 == the ARGB32 LE (B,G,R,A) shmem layout.
    if (!composed && !jihad_offscreen_readback(mWidget, dst, w * 4, w, h)) return -1;
    long nonblank = 0;
    (void)composed;
    for (int i = 0; i < w * h; ++i) {
      unsigned char* o = dst + (size_t)i * 4;   // B,G,R,A
      if (!(o[0] > 240 && o[1] > 240 && o[2] > 240)) ++nonblank;
      o[3] = 0xff;
    }
    return nonblank;
  }
#ifdef JIHAD_OFFSCREEN_ONLY
  return -1;   // device build: only the offscreen path exists
}
#else
  if (!mWindow) return -1;
  GdkWindow* gw = gtk_widget_get_window(mWindow);
  if (!gw) return -1;
  gint w = 0, h = 0;
  gdk_drawable_get_size(GDK_DRAWABLE(gw), &w, &h);
  if (dstBytes < (size_t)w * h * 4) return -1;
  GdkPixbuf* pb = gdk_pixbuf_get_from_drawable(nullptr, GDK_DRAWABLE(gw),
                    gdk_colormap_get_system(), 0, 0, 0, 0, w, h);
  if (!pb) return -1;
  int nch = gdk_pixbuf_get_n_channels(pb);
  int rs = gdk_pixbuf_get_rowstride(pb);
  guchar* px = gdk_pixbuf_get_pixels(pb);
  long nonblank = 0;
  for (int y = 0; y < h; ++y) {
    for (int x = 0; x < w; ++x) {
      guchar* p = px + y * rs + x * nch;
      unsigned char* o = dst + ((size_t)y * w + x) * 4;
      o[0] = p[2]; o[1] = p[1]; o[2] = p[0]; o[3] = 0xff;   // B,G,R,A (ARGB32 LE)
      if (!(p[0] > 240 && p[1] > 240 && p[2] > 240)) ++nonblank;
    }
  }
  g_object_unref(pb);
  return nonblank;
}
#endif // !JIHAD_OFFSCREEN_ONLY

} // namespace jihad
