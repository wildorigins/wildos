#!/usr/bin/env python3
"""Goes through the installer's pages in a language and looks for English left
over and for text that does not fit.

  check-pages.py <language> <folder for screenshots>
  check-pages.py en_GB:<language> <folder>
                                    starts in the first, gets as far as the
                                    disk, and changes language on page one
  check-pages.py pseudo <folder>    every text half as long again, and marked,
                                    so one that skips translation stands out

Runs inside the container run-check.sh sets up: the real, patched Calamares
under Xvfb, with a made-up disk that has Windows on it. It never presses
Install; the pages after that are brought up on their own.
"""
import json
import os
import re
import socket
import subprocess
import sys
import time
import xml.etree.ElementTree as ET

PKG = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# What stays the same in every language: names, numbers, units of nothing.
SAME = re.compile(r'^(Wild OS|Windows|Windows \(C:\)|WildOS|[\d\s.,:%/·•×+-]+|\d+\.|[A-Z]{1,5}|[\w.-]+/[\w.-]+)?$')


# The licence is only ever in English, languages are named in themselves,
# layouts keep their English name in a language xkeyboard-config lacks, and
# a failed install shows the error and the log as they are.
ENGLISH_ANYWAY = ('2-terms-full', '1-language', '1-language-search', '9-failed', '9-failed-log')


class Installer:
    def __init__(self, language):
        self.path = '/tmp/probe.sock'
        env = {**os.environ, 'QT_QPA_GENERIC_PLUGINS': 'wildosprobe' + (',wildoslayout' if os.environ.get('WILDOS_LAYOUT') else ''), 'WILDOS_PROBE': self.path,
               'LANG': (language if '_' in language else 'en_GB') + '.UTF-8', 'QT_QUICK_BACKEND': 'software',
               'QT_QPA_PLATFORM': 'xcb', 'LC_ALL': ''}
        self.log = open('/tmp/calamares.log', 'w')
        if os.path.exists(self.path):
            os.unlink(self.path)
        self.process = subprocess.Popen(['calamares', '-D6'], env=env, stdout=self.log, stderr=self.log)
        for _ in range(100):
            time.sleep(0.3)
            try:
                self.socket = socket.socket(socket.AF_UNIX)
                self.socket.connect(self.path)
                break
            except OSError:
                pass
        self.file = self.socket.makefile('rw', encoding='utf-8')
        for _ in range(100):
            time.sleep(0.5)
            if 'value' in self.ask(do='eval', page='calamares-navigation', js='ViewManager.currentStepIndex'):
                break
        time.sleep(4)

        # tools/check-layout.py asks for its own, stricter look as well.
        self.layout = None
        if os.environ.get('WILDOS_LAYOUT'):
            one = socket.socket(socket.AF_UNIX)
            one.connect(os.environ['WILDOS_LAYOUT'])
            self.layout = one.makefile('rw', encoding='utf-8')

    def placed(self, name, texts):
        """Every item on screen, for tools/layout/judge.py, and the disk
        page's own widgets, which only the probe here can read."""
        with open(os.path.join(os.environ['WILDOS_LAYOUT_OUT'], name + '.widgets.json'), 'w', encoding='utf-8') as f:
            json.dump([t for t in texts if t['wrong']], f, ensure_ascii=False)
        self.layout.write(json.dumps({'do': 'dump', 'into': os.path.join(os.environ['WILDOS_LAYOUT_OUT'], name + '.items.json')}) + '\n')
        self.layout.flush()
        self.layout.readline()

    def ask(self, **request):
        self.file.write(json.dumps(request) + '\n')
        self.file.flush()
        return json.loads(self.file.readline())

    def js(self, page, code):
        answer = self.ask(do='eval', page=page, js=code)
        if 'error' in answer:
            raise SystemExit(f'{page}: {code}: {answer["error"]}')
        return answer.get('value')


def english():
    """Our English texts as patterns, with the contexts that have them."""
    out = []
    for ctx in ET.parse(os.path.join(PKG, 'i18n', 'wildos-installer_fr.ts')).getroot().iter('context'):
        for msg in ctx.iter('message'):
            source, target = msg.findtext('source'), msg.findtext('translation') or ''
            # A size is the same in most languages, and '.+ GB' would match far more.
            if source != target and re.sub(r'%\w|[GM]B', '', source).strip(' ,()'):
                out.append(re.compile(re.sub(r'%(\w)', '.+', re.escape(source).replace(r'\%', '%')) + '$'))
    return out


def main(language, out):
    os.makedirs(out, exist_ok=True)
    pseudo = language == 'pseudo'
    start, _, language = language.rpartition(':')
    app = Installer('en_GB' if pseudo else start or language)
    sources = english()
    problems = 0
    seen = set()

    def look(name):
        nonlocal problems
        time.sleep(1.2)
        app.ask(do='shot', file=os.path.join(out, name + '.png'))
        texts = app.ask(do='texts')['texts']
        if app.layout:
            app.placed(name, texts)
        for t in texts:
            plain = re.sub(r'<[^>]+>', '', t['text']).strip()
            wrong = list(t['wrong'])
            if pseudo and name in ENGLISH_ANYWAY and not wrong:
                continue
            if pseudo:
                if '\u27e6' not in plain and not SAME.match(plain):
                    wrong.append('not translated')
            elif not language.startswith('en') and any(p.match(plain) for p in sources):
                wrong.append('English')
            if wrong and (t['text'], *wrong) not in seen:
                seen.add((t['text'], *wrong))
                problems += 1
                print(f'{name:22} {t["where"]:28} {", ".join(wrong)}: {plain[:90]!r}')

    def tab(page):
        """Everything Tab reaches, once round; each must have a name."""
        reached = []
        for _ in range(40):
            now = app.ask(do='keys', keys='Tab')['focus']
            if not now or now[0] in reached:
                break
            reached.append(now[0])
        print(f'{page}, by keyboard:', '; '.join(reached))
        for one in reached:
            if one.endswith((': ', ' ')) or ('NO NAME' in one and 'RootItem' not in one):
                print(f'{page}: no name for a screen reader: {one}')

    nav = 'calamares-navigation'
    step = 'ViewManager.currentStepIndex'

    def advance(to):
        for _ in range(8):
            if app.js(nav, step) >= to:
                return
            app.js(nav, 'ViewManager.next()')
            time.sleep(1)
        print(f'cannot reach step {to}, at {app.js(nav, step)}')

    if pseudo:
        app.ask(do='pseudo', on=True)
        # The widgets of the disk page read their texts on this event.
        app.js('keyboardq', 'Language.pick("en_US")')
        app.ask(do='pseudo', on=True)

    if start:
        app.js(nav, 'ViewManager.next()')
        app.js('licence', 'Installer.licenceAccepted = true')
        advance(5)
        for _ in range(8):
            if app.js(nav, step) > 0:
                app.js(nav, 'ViewManager.back()')
        time.sleep(1)
        # Back to a person who has accepted nothing yet.
        app.js('licence', 'Installer.licenceAccepted = false')
        app.js('keyboardq', f'Language.pick("{language}")')

    def held(page):
        """Continue must wait on this page."""
        if app.js(nav, 'String(ready)') != 'false':
            print(f'{page}: Continue does not wait')

    def ends(page, name, scroller='page'):
        """The page, and what is below it where it scrolls."""
        look(name)
        over = app.js(page, scroller + '.overflow')
        if over > 1:
            print(f'{name}: scrolls by {round(over)}')
            app.js(page, scroller + '.toEnd()')
            look(name + '-end')
            app.js(page, scroller + '.toTop()')

    def disk():
        """Where to install, and the disk editor."""
        look('5-disk')
        tab('5-disk')
        for size in ('smallest', 'half', 'recommended'):
            said = app.ask(do='press', name=size)
            if 'ok' in said:
                look(f'5-disk-{size}')
        cards = app.ask(do='choose')['ok']
        if cards > 3:
            app.ask(do='choose', at=2)
            look('5-disk-replace')
            # Under the cards, the first partition that can be picked.
            app.ask(do='choose', at=cards)
            look('5-disk-replace-picked')
            tab('5-disk-replace-picked')
        app.ask(do='choose', at=int(cards > 2))
        look('5-disk-erase')
        # As pressing Continue leaves it: the keyboard in the footer.
        app.ask(do='keys', keys='Tab')
        app.ask(do='choose', last=True)
        time.sleep(1)
        app.js(nav, 'ViewManager.next()')
        look('5-disk-editor')
        held('Disk editor')
        tab('5-disk-editor')
        print('system on the last part:', app.ask(do='role', row=0, role='system'))
        look('5-disk-editor-system')
        if app.js(nav, 'String(ready)') != 'true':
            print('Disk editor: Continue still waits with a system part')
        tab('5-disk-editor-system')
        app.js(nav, 'ViewManager.back()')
        time.sleep(1)
        app.ask(do='choose')

    if os.environ.get('WILDOS_CHECK_ONLY') == 'disk':
        app.js(nav, 'ViewManager.next()')
        app.js('licence', 'Installer.licenceAccepted = true')
        advance(5)
        disk()
        print(f'{language}: {problems} to look at, screenshots in {out}')
        app.process.terminate()
        return

    # Change on the overview, and Continue back to it, with a plan made in the
    # disk editor ("change") or one partition replaced ("replace"), which has
    # to survive all of it.
    only = os.environ.get('WILDOS_CHECK_ONLY')
    if only in ('change', 'replace'):
        def plan():
            return app.js(nav, 'JSON.stringify([Global.value("wildosPlan"), Global.value("partitions")])')

        def expect(what, at):
            time.sleep(1)
            now = app.js(nav, step)
            print(f'{what}: step {now}', 'ok' if now == at else f'WRONG, expected {at}')

        app.js(nav, 'ViewManager.next()')
        app.js('licence', 'Installer.licenceAccepted = true')
        advance(5)
        if only == 'replace':
            cards = app.ask(do='choose', at=2)['ok']
            print('Continue before a partition is picked:', app.js(nav, 'String(ready)'))
            print('partition picked:', app.ask(do='choose', at=cards))
        else:
            app.ask(do='choose', last=True)
            time.sleep(1)
            app.js(nav, 'goNext()')
            time.sleep(1)
            print('system on the last part:', app.ask(do='role', row=0, role='system'))
            print(app.ask(do='rows'))
        time.sleep(1)
        look(f'{only}-planned')
        app.js(nav, 'goNext()')
        expect('the plan made, Continue', 6)
        app.js('encryption', 'encrypt = false')
        app.js(nav, 'goNext()')
        expect('password, Continue', 7)
        before = plan()
        if '"mode"' not in before:
            print('NO PLAN to keep:', before[:200])
        for name in ('languageStep', 'setupStep'):
            app.js('summaryq', f'goBackTo({name})')
            expect(f'Change {name}', app.js('summaryq', name))
            app.js(nav, 'goNext()')
            expect('Continue', 7)
            print('the plan is', 'kept' if plan() == before else 'LOST')
        app.js('summaryq', 'goBackTo(diskStep)')
        expect('Change diskStep', 5)
        if only == 'change':
            print('the editor is', 'open' if app.js(nav, 'String(Global.value("wildosEditorOpen"))') == 'true' else 'CLOSED')
        look(f'{only}-disk')
        app.js(nav, 'goNext()')
        expect('Continue', 6)
        app.js(nav, 'goNext()')
        expect('Continue', 7)
        print('the plan is', 'kept' if plan() == before else 'LOST')
        look(f'{only}-overview')
        # After Back the pages are gone through one by one again.
        app.js('summaryq', 'goBackTo(setupStep)')
        app.js(nav, 'goBack()')
        expect('Change, then Back', 2)
        app.js(nav, 'goNext()')
        expect('Continue', 4)
        app.js(nav, 'goNext()')
        expect('Continue', 5)
        app.process.terminate()
        return

    # With WILDOS_CHECK_POOL a folder whose bios/ has a damaged package in it.
    if os.environ.get('WILDOS_CHECK_ONLY') == 'stick':
        app.js(nav, 'ViewManager.next()')
        app.js('licence', 'Installer.licenceAccepted = true')
        advance(2)
        time.sleep(3)
        look('3-stick')
        held('Damaged USB stick')
        print('says:', app.js(nav, 'note'))
        app.process.terminate()
        return

    look('1-language')
    tab('1-language')
    lang = 'Global.value("localeConf")'
    advance(1)
    look('2-terms')
    tab('2-terms')
    held('Terms')
    app.js('licence', 'licenceWindow.openAtWarranty()')
    look('2-terms-full')
    app.js('licence', 'licenceWindow.close()')
    app.js('licence', 'Installer.licenceAccepted = true')
    advance(2)
    ends('welcomeq', '3-this-pc')
    tab('3-this-pc')
    for topic in ('general', 'choosing', 'virtualisation', 'uefi', 'bitlocker', 'faststartup', 'dirty', 'space', 'encryption'):
        app.js('welcomeq', f'Installer.openHelp("{topic}", Qt.resolvedUrl("HelpPanel.qml"))')
        look(f'3-help-{topic}')
    print('Tab in the help panel stays in it:', app.ask(do='keys', keys='Tab Tab Shift+Tab')['focus'])
    app.ask(do='keys', keys='Esc')
    time.sleep(1)
    print('Esc closes it, back to:', app.ask(do='keys', keys='Shift')['focus'], app.js('welcomeq', 'String(Installer.helpTopic)'))
    print('installs with', app.js('welcomeq', f'{lang}.LANG + ", dates in " + {lang}.LC_TIME + ", " + Global.value("locationRegion")'
                                              ' + "/" + Global.value("locationZone")'))
    advance(4)
    ends('setup', '4-setup')
    tab('4-setup')
    print('Wild OS starts on:', app.js('setup', 'String(Installer.setup.feel)'))
    for key, value in (('wm', 'true'), ('gm', 'true'), ('ac', 'true'), ('apps', '"pick"'), ('br', '"Firefox"')):
        app.js('setup', f'set("{key}", {value})')
    ends('setup', '4-setup-yes')
    for screen in ('win', 'game', 'apps'):
        app.js('setup', f'Installer.setupPage = "{screen}"')
        ends('setup', f'4-setup-{screen}')
        tab(f'4-setup-{screen}')
        if screen == 'win':
            held('Windows programs')
    app.js('setup', 'Installer.setupPage = "ask"')
    print('answers:', app.js('setup', 'Global.value("wildosSetupJson")'))
    advance(5)
    disk()
    advance(6)
    ends('encryption', '6-password')
    print('The password box has the keyboard:', app.ask(do='keys', keys='Shift')['focus'])
    tab('6-password')
    held('Disk password')
    app.js('encryption', 'encrypt = false')
    ends('encryption', '6-password-off')
    app.js('encryption', 'encrypt = true')
    app.ask(do='show', page='summaryq')
    app.js('summaryq', 'onActivate()')
    for mode, other in (('alongside', 'Windows'), ('erase', 'Windows'), ('replace', 'Windows'), ('manual', '')):
        app.js('summaryq', f'plan = {{mode: "{mode}", other: "{other}", disk: "Samsung SSD 990 PRO 1TB", '
                           'diskSize: 1e12, otherSize: 4e11, wildosSize: 6e11, erase: ["Windows (C:)"], eraseNode: "/dev/nvme0n1p5", eraseSize: 4e11}')
        ends('summaryq', f'7-ready-{mode}')
    app.ask(do='show', page='show')
    app.js('show', 'onActivate()')
    for part in (0.1, 0.45, 0.9):
        app.js('show', f'progress = {part}')
        look(f'8-installing-{round(part * 100)}')
    app.ask(do='show', page='finishedq')
    look('9-finished')
    app.js('finishedq', 'keptOther = true, keptWindows = true, keyAdded = true, keyAsked = true')
    ends('finishedq', '9-finished-key', 'done')
    tab('9-finished')
    app.js('finishedq', 'choosingDrive = true')
    ends('finishedq', '9-finished-drive', 'done')
    app.js('finishedq', 'choosingDrive = false, wroteDown = true, Installer.keySaved = true')
    look('9-finished-saved')
    app.js('finishedq', 'failed = true, stage = 2, problem = "Failed to unpack the image. rsync failed with error code 23."')
    look('9-failed')
    app.js('finishedq', 'Installer.openHelp("log", Qt.resolvedUrl("HelpPanel.qml"))')
    look('9-failed-log')
    print(f'{language}: {problems} to look at, screenshots in {out}')
    app.process.terminate()


if __name__ == '__main__':
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(*sys.argv[1:])
