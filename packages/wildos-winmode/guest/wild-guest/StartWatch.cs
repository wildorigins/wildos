using System;
using System.Collections.Generic;
using System.IO;
using System.Threading;

namespace WildOS.Guest
{
    // Tells Wild OS when the programs in Windows' Start menu change, however
    // they got there: an installer opened in Wild OS, one run on the Windows
    // desktop, a download inside another app, the Microsoft Store.
    sealed class StartWatch
    {
        // After the last change, in milliseconds. An installer makes its
        // shortcuts one at a time, sometimes before the program they open is
        // in place, so the list is asked for again a little later.
        static readonly int[] tellAfter = { 2000, 15000, 60000 };

        readonly Dictionary<string, FileSystemWatcher> watchers = new Dictionary<string, FileSystemWatcher>(StringComparer.OrdinalIgnoreCase);
        readonly Action<string> tell;
        readonly Timer timer;
        readonly string started = DateTime.UtcNow.Ticks.ToString("x");
        int pass;
        long count;

        public StartWatch(Action<string> tell)
        {
            this.tell = tell;
            timer = new Timer(delegate { Tell(); }, null, Timeout.Infinite, Timeout.Infinite);
        }

        // Different each time the list may have changed, and after each start
        // of Windows.
        public string Mark
        {
            get { lock (watchers) return started + "-" + count; }
        }

        // Called every few seconds: the account's folders only exist once it
        // has signed in, and a watcher whose folder went away is made again.
        public void Ensure(string account)
        {
            Watch(Environment.ExpandEnvironmentVariables(@"%ProgramData%\Microsoft\Windows\Start Menu\Programs"), true);
            if (!Paths.Account(account)) return;
            string home = (Environment.GetEnvironmentVariable("SystemDrive") ?? "C:") + @"\Users\" + account + @"\AppData\";
            Watch(home + @"Roaming\Microsoft\Windows\Start Menu\Programs", true);
            // A Store app has no shortcut, but each gets a folder here.
            Watch(home + @"Local\Packages", false);
        }

        void Watch(string folder, bool shortcuts)
        {
            lock (watchers)
            {
                if (watchers.ContainsKey(folder) || !Directory.Exists(folder)) return;
                FileSystemWatcher w = null;
                try
                {
                    w = new FileSystemWatcher(folder, shortcuts ? "*.lnk" : "*");
                    w.IncludeSubdirectories = shortcuts;
                    w.NotifyFilter = shortcuts ? NotifyFilters.FileName | NotifyFilters.LastWrite : NotifyFilters.DirectoryName;
                    w.Created += delegate { Changed(); };
                    w.Deleted += delegate { Changed(); };
                    w.Renamed += delegate { Changed(); };
                    if (shortcuts) w.Changed += delegate { Changed(); };
                    w.Error += delegate { Lost(folder); };
                    w.EnableRaisingEvents = true;
                    watchers[folder] = w;
                }
                catch (Exception e)
                {
                    if (w != null) w.Dispose();
                    Log.Write("start menu: can't watch " + folder + ": " + e.Message);
                }
            }
        }

        // More changes at once than Windows kept, or the folder is gone.
        void Lost(string folder)
        {
            lock (watchers)
            {
                FileSystemWatcher w;
                if (watchers.TryGetValue(folder, out w))
                {
                    watchers.Remove(folder);
                    w.Dispose();
                }
            }
            Changed();
        }

        void Changed()
        {
            lock (watchers)
            {
                pass = 0;
                timer.Change(tellAfter[0], Timeout.Infinite);
            }
        }

        void Tell()
        {
            string mark;
            lock (watchers)
            {
                count++;
                pass++;
                if (pass < tellAfter.Length) timer.Change(tellAfter[pass] - tellAfter[pass - 1], Timeout.Infinite);
                mark = started + "-" + count;
            }
            tell(mark);
        }
    }
}
