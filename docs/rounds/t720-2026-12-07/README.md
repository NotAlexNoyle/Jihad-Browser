# T-720 and T-721 on the device, 2026-12-07

r1.sh (1:53 to 2:23 PM): the bundle of b1d99928 (the daemon's `cardhook` inject verb, the page console trace) to the
three shells, the T-720 card JS to Enyo and Mochi, then:

- links-noapp: PASS in Enyo (133 s) and Mochi (126 s): the card's "[test-hook] armed", "No app on this device opens
  this link." for mailto:, tel: and sms:, no app opened, the page's picture kept, the card answering, then an unarmed
  tap opening Email. (push-card-js.sh's Enyo "FAIL: card did not prove reload" is its stamp living in source/Browser.js,
  which was not pushed; the run proves the new BrowserApp.js loaded. Push Browser.js along to keep the proof.)
- youtube-live-diag (trace on) and youtube-live-diag-plain (trace off), Enyo, the 24/7 live stream, software: the
  page's console is CSP warnings, "unreachable code" warnings of www.google.com's script and one CORS refusal; the media
  lines show the pre-roll ads (MediaSource 1: opus + avc1.4D401E, duration 15 s, endOfStream; MediaSource 2: 6 s), then
  the main video fails. The player's debug text: {"errorCode":"ump.spsrejectfailure","errorMessage":"Something went
  wrong. Refresh ..."}. UMP is YouTube's SABR streaming format, sps its stream protection status: the main video's stream
  is refused when the page's attestation (a proof of origin made by YouTube's BotGuard script) is missing or rejected
  (the agent's knowledge, to be confirmed on the device). The whole daemon logs: youtube-live-diag*-log.txt.gz.
