import sys
from playwright.sync_api import sync_playwright
f,o,w,h,tr=sys.argv[1:6]
with sync_playwright() as p:
    b=p.chromium.launch();g=b.new_page(viewport=dict(width=int(w),height=int(h)));g.goto('file:///home/claude/rb/'+f);g.evaluate("document.fonts.ready");g.wait_for_timeout(400);g.screenshot(path=o,omit_background=tr=='1',**({'type':'jpeg','quality':93} if o.endswith('jpg') else {}));b.close()
