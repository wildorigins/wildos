using System;
using System.Collections.Generic;
using System.IO;
using System.Reflection;
using System.Text;
using System.Text.RegularExpressions;
using System.Threading;
using Microsoft.Win32;

namespace WildOS.Guest
{
    // The programs in Windows' Start menu, for Wild OS's Start entries.
    // Shortcuts are read through the Shell's own WScript.Shell object, the
    // same reading Explorer does. The skip list is the old builder's.
    // Microsoft Store apps have no shortcut; the session helper lists them
    // (Packages) and they join the list here.
    static class Apps
    {
        static readonly Regex skip = new Regex(
            "uninstall|setup|readme|help|documentation|license|licence|website|support|release notes|administrative tools|windows tools|" +
            "accessibility|system tools|database compare|spreadsheet compare|telemetry|language preferences|office tools",
            RegexOptions.IgnoreCase);

        // On a thread of its own: Windows Installer only reads its shortcuts
        // in a single threaded apartment, and the service's threads aren't.
        public static List<object> List(string account, bool icons)
        {
            List<object> list = null;
            Exception error = null;
            var reader = new Thread(delegate()
            {
                try { list = Read(account, icons); }
                catch (Exception e) { error = e; }
            });
            reader.SetApartmentState(ApartmentState.STA);
            reader.IsBackground = true;
            reader.Start();
            reader.Join();
            if (error != null) throw new InvalidOperationException(error.Message, error);
            return list;
        }

        static List<object> Read(string account, bool icons)
        {
            var roots = new List<string>
            {
                Environment.ExpandEnvironmentVariables(@"%ProgramData%\Microsoft\Windows\Start Menu\Programs"),
            };
            if (Paths.Account(account))
            {
                string drive = Environment.GetEnvironmentVariable("SystemDrive") ?? "C:";
                roots.Add(drive + @"\Users\" + account + @"\AppData\Roaming\Microsoft\Windows\Start Menu\Programs");
            }
            Type shellType = Type.GetTypeFromProgID("WScript.Shell");
            object shell = shellType == null ? null : Activator.CreateInstance(shellType);
            var seen = new Dictionary<string, bool>(StringComparer.OrdinalIgnoreCase);
            var result = new List<object>();
            string windir = Environment.GetFolderPath(Environment.SpecialFolder.Windows);
            string systemProfile = Environment.GetFolderPath(Environment.SpecialFolder.UserProfile);
            string sid = GuestService.AccountSid(account);
            foreach (string root in roots)
            {
                if (!Directory.Exists(root)) continue;
                string[] links;
                try { links = Directory.GetFiles(root, "*.lnk", SearchOption.AllDirectories); }
                catch (Exception) { continue; }
                foreach (string lnk in links)
                {
                    string name = Path.GetFileNameWithoutExtension(lnk);
                    if (skip.IsMatch(name) || seen.ContainsKey(name) || shell == null) continue;
                    string target, arguments;
                    try
                    {
                        object link = shellType.InvokeMember("CreateShortcut", BindingFlags.InvokeMethod, null, shell, new object[] { lnk });
                        target = (string)link.GetType().InvokeMember("TargetPath", BindingFlags.GetProperty, null, link, null);
                        arguments = (string)link.GetType().InvokeMember("Arguments", BindingFlags.GetProperty, null, link, null);
                    }
                    catch (Exception)
                    {
                        continue;
                    }
                    target = Installed(lnk, sid) ?? target;
                    // A shortcut kept relative to the user's own folders (an
                    // app installed just for the account, like Termius)
                    // resolves against this service's profile, SYSTEM's;
                    // it belongs in the account's.
                    if (!string.IsNullOrEmpty(target) && Paths.Account(account) &&
                        target.StartsWith(systemProfile, StringComparison.OrdinalIgnoreCase))
                    {
                        string sysDrive = Environment.GetEnvironmentVariable("SystemDrive") ?? "C:";
                        target = sysDrive + @"\Users\" + account + target.Substring(systemProfile.Length, target.Length - systemProfile.Length);
                    }
                    // Any program can put a shortcut in the account's Start
                    // menu, and this runs as LocalSystem: a target on
                    // \server\share would have the computer sign in to that
                    // server just to look at it.
                    target = Paths.ForService(target, account);
                    if (target == null || !target.EndsWith(".exe", StringComparison.OrdinalIgnoreCase) || !File.Exists(target)) continue;
                    if (target.StartsWith(windir, StringComparison.OrdinalIgnoreCase)) continue;
                    seen[name] = true;
                    var app = new Dictionary<string, object>();
                    app["name"] = name;
                    app["target"] = target;
                    app["arguments"] = arguments ?? "";
                    app["shortcut"] = lnk;
                    if (icons)
                    {
                        byte[] ico = null;
                        try { ico = Icons.FromExecutable(target); } catch (Exception) { }
                        app["icon"] = ico == null ? null : Convert.ToBase64String(ico);
                    }
                    result.Add(app);
                }
            }
            return result;
        }

        // Windows Installer can make a shortcut that names the product instead
        // of a program. Its target then reads as the copy of the icon under
        // C:\Windows\Installer, or the account's own folder for an app
        // installed just for it, so the program itself is asked for. Null for
        // an ordinary shortcut. Needs a thread in a single threaded apartment.
        static string Installed(string lnk, string sid)
        {
            var productCode = new StringBuilder(39);
            var feature = new StringBuilder(39);
            var componentCode = new StringBuilder(39);
            // For an app installed just for the account this can fail after
            // filling in the product, which is enough to go on.
            Native.MsiGetShortcutTarget(lnk, productCode, feature, componentCode);
            string product = productCode.ToString();
            if (product.Length != 38) return null;
            foreach (int context in new[] { Native.MSIINSTALLCONTEXT_MACHINE, Native.MSIINSTALLCONTEXT_USERUNMANAGED, Native.MSIINSTALLCONTEXT_USERMANAGED })
            {
                bool machine = context == Native.MSIINSTALLCONTEXT_MACHINE;
                if (!machine && sid == null) continue;
                string component = componentCode.Length == 38 ? componentCode.ToString() :
                    OnlyComponent(product, feature.ToString(), machine ? "S-1-5-18" : sid);
                if (component == null) continue;
                var path = new StringBuilder(1024);
                int length = path.Capacity;
                int state = Native.MsiGetComponentPathEx(product, component, machine ? null : sid, context, path, ref length);
                if (state == Native.INSTALLSTATE_LOCAL && path.Length > 0) return path.ToString();
            }
            return null;
        }

        // A shortcut to a feature with one component leaves the component out,
        // so it is read from the product's record, which keeps a feature's
        // components as 20 characters each.
        static string OnlyComponent(string product, string feature, string sid)
        {
            string packed = new Guid(product).ToString("N");
            var order = new[] { 7, 6, 5, 4, 3, 2, 1, 0, 11, 10, 9, 8, 15, 14, 13, 12, 17, 16, 19, 18, 21, 20, 23, 22, 25, 24, 27, 26, 29, 28, 31, 30 };
            var name = new StringBuilder(32);
            foreach (int i in order) name.Append(packed[i]);
            using (RegistryKey key = Registry.LocalMachine.OpenSubKey(
                @"SOFTWARE\Microsoft\Windows\CurrentVersion\Installer\UserData\" + sid + @"\Products\" + name + @"\Features"))
            {
                if (key == null) return null;
                if (feature.Length == 0)
                {
                    string[] features = key.GetValueNames();
                    if (features.Length != 1) return null;
                    feature = features[0];
                }
                string components = key.GetValue(feature) as string;
                // After a character 2 comes the feature this one is under.
                int parent = components == null ? -1 : components.IndexOf((char)2);
                if (parent >= 0) components = components.Substring(0, parent);
                return components == null || components.Length != 20 ? null : Unpack(components);
            }
        }

        // Windows Installer's own base 85 for a GUID: five characters for each
        // four bytes, the lowest digit first.
        const string Digits = "!$%&'()*+,-.0123456789=?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[]^_`abcdefghijklmnopqrstuvwxyz{}~";

        static string Unpack(string text)
        {
            var bytes = new byte[16];
            for (int word = 0; word < 4; word++)
            {
                ulong value = 0;
                for (int i = 4; i >= 0; i--)
                {
                    int digit = Digits.IndexOf(text[word * 5 + i]);
                    if (digit < 0) return null;
                    value = value * 85 + (ulong)digit;
                }
                for (int i = 0; i < 4; i++) bytes[word * 4 + i] = (byte)(value >> (8 * i));
            }
            return new Guid(bytes).ToString("B").ToUpperInvariant();
        }

        // The session helper's Store apps, after the shortcuts: one with the
        // same name as a shortcut is the same app. Only the fields Wild OS
        // reads go on, each checked, since the list comes from a program
        // running as the account.
        public static void AddPackaged(List<object> result, List<object> packaged)
        {
            var seen = new Dictionary<string, bool>(StringComparer.OrdinalIgnoreCase);
            foreach (object o in result)
            {
                var d = o as Dictionary<string, object>;
                string name = d == null ? null : Json.Str(d, "name");
                if (name != null) seen[name] = true;
            }
            foreach (object o in packaged)
            {
                var d = o as Dictionary<string, object>;
                if (d == null) continue;
                string name = (Json.Str(d, "name") ?? "").Trim();
                string id = Json.Str(d, "aumid");
                string target = Json.Str(d, "target");
                if (name.Length == 0 || name.Length > 200 || skip.IsMatch(name) || seen.ContainsKey(name) || !Packages.IsAumid(id)) continue;
                if (target == null || !(target == Packages.AppsFolder + id || Paths.Local(target) != null)) continue;
                seen[name] = true;
                var app = new Dictionary<string, object>();
                app["name"] = name;
                app["target"] = target;
                app["arguments"] = "";
                app["aumid"] = id;
                app["package"] = Packages.Family(id);
                if (d.ContainsKey("icon")) app["icon"] = Json.Str(d, "icon");
                result.Add(app);
            }
        }
    }
}
