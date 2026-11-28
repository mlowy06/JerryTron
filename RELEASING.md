# How to put JerryTron on GitHub

Do these in order. Don't skip any.

**How to use Terminal (you'll need this a few times):**
- To open it: press **Command + Space**, type **Terminal**, press **Enter**.
- To run a command: click the grey box's copy button (or select all the text in the box and press **Command + C**),
  click in the Terminal window, press **Command + V**, then press **Enter**.
- Always copy the whole box, exactly.

---

## Step 1: Put the JerryTron folder in Documents

1. Open Terminal.
2. Copy and paste this, then press Enter:

```
if [ -d ~/Downloads/JerryTron ]; then mv ~/Downloads/JerryTron ~/Documents/; else unzip -q ~/Downloads/JerryTron.zip -d ~/Documents; fi; open ~/Documents/JerryTron
```

**You should see:** a Finder window opens showing the JerryTron folder (with files like `README.md` and `CMakeLists.txt`).

---

## Step 2: Check your Apple certificates

1. Copy and paste this into Terminal, then press Enter:

```
security find-identity -v | grep "Developer ID"
```

**You should see two lines:** one with `Developer ID Application` and one with `Developer ID Installer`.

- **If you see both:** go to Step 4.
- **If one or both are missing, or nothing shows up:** do Step 3.

---

## Step 3: Make the missing certificates (only if Step 2 was missing something)

1. Open **Xcode**.
2. In the top-left menu bar, click **Xcode** → **Settings…**
3. Click the **Accounts** tab.
4. Click your Apple ID on the left. (Not there? Click **+** at the bottom left, pick **Apple ID**, and sign in.)
5. Click your team on the right, then click **Manage Certificates…**
6. Click the **+** at the bottom left → click **Developer ID Application**.
7. Click **+** again → click **Developer ID Installer**.
8. Click **Done** and close Xcode.
9. Go back to Step 2 and check again. You should now see both lines.

> If the Developer ID options are greyed out, you're not the "Account Holder" on your developer account.
> Only the Account Holder can make these.

---

## Step 4: Save both certificates into one file

1. Copy and paste this into Terminal, then press Enter (it opens Keychain Access):

```
open -a "Keychain Access"
```

2. On the left side, under **Default Keychains**, click **login**.
3. At the top, click the **My Certificates** tab.
4. Find the one that starts with **Developer ID Application:** and click it once.
5. Hold down **Command** and click the one that starts with **Developer ID Installer:**. Both should now be highlighted.
6. Right-click (two-finger click) on one of them → click **Export 2 items…**
7. Fill in the box:
   - **Save As:** `certs`
   - **Where:** Desktop
   - **File Format:** Personal Information Exchange (.p12)
8. Click **Save**.
9. It asks you to make a password. Make one, type it in both boxes, and **write it down**. You need it in Step 7.
10. If it asks for your Mac password, type it and click **Allow** (it may ask twice).

**You should see:** a file called `certs.p12` on your Desktop.

---

## Step 5: Make an Apple app password

1. In your web browser, go to **account.apple.com** and sign in.
2. Click **Sign-In and Security** → **App-Specific Passwords**.
3. Click **+** (or **Generate an app-specific password**).
4. Name it `JerryTron` and click **Create**.
5. It shows a password like `abcd-efgh-ijkl-mnop`. **Copy it into Notes for now.** You need it in Step 7.

---

## Step 6: Put the project on GitHub

1. Go to **github.com** and make a free account (skip if you have one).
2. Download **GitHub Desktop** from **desktop.github.com**, install it, open it, and sign in with your GitHub account.
3. In GitHub Desktop's top menu bar, click **File** → **Add Local Repository…**
4. Click **Choose…**, go to **Documents**, click the **JerryTron** folder, and click **Open**.
5. A message says it's not a repository yet. Click the blue link **create a repository**.
6. In the box that opens:
   - **Name:** leave it as `JerryTron`
   - **Git Ignore:** None
   - **License:** GNU Affero General Public License v3.0
7. Click **Create Repository**.
8. Click the **Publish repository** button at the top.
9. **Untick "Keep this code private".** (Important, or nobody can download it.)
10. Click **Publish Repository**.

**You should see:** GitHub Desktop says it's published. On github.com, you now have a JerryTron repository.

---

## Step 7: Give GitHub your signing info (5 "secrets")

First, get two things ready in Terminal.

**A) Copy your certificate file as text.** Copy and paste this, then press Enter:

```
base64 -i ~/Desktop/certs.p12 | pbcopy && echo "COPIED - now paste it into GitHub"
```

Don't copy anything else until you've pasted it into GitHub below.

**B) Find your Team ID.** Copy and paste this, then press Enter:

```
security find-identity -v | grep "Developer ID Application" | sed -E 's/.*\(([A-Z0-9]{10})\)".*/\1/'
```

It prints a 10-character code like `AB12CD34EF`. That's your Team ID.

**Now add the secrets:**

1. On github.com, open your **JerryTron** repository.
2. Click **Settings** (top row, with the gear icon).
3. On the left, click **Secrets and variables** → **Actions**.
4. Click the green **New repository secret** button.
5. Type the **Name** exactly as shown below, put the value in the **Secret** box, then click **Add secret**.
6. Repeat for all five:

| Name (type exactly) | Secret (what to put in) |
|---|---|
| `MACOS_CERTS_P12` | Press **Command + V** (from part A above) |
| `MACOS_CERTS_PASSWORD` | The password you made in Step 4 |
| `APPLE_ID` | Your Apple ID email |
| `APPLE_APP_PASSWORD` | The app password from Step 5 |
| `APPLE_TEAM_ID` | The 10-character code from part B above |

**You should see:** five secrets listed on that page.

**Last thing:** delete the certificate file from your Desktop. Copy and paste this into Terminal, then press Enter:

```
rm ~/Desktop/certs.p12 && echo "DELETED"
```

Also delete the app password from Notes.

---

## Step 8: Build JerryTron

1. On github.com, open your **JerryTron** repository.
2. Click the **Actions** tab at the top.
3. If you see a green button that says something like **I understand my workflows, go ahead and enable them**, click it.
4. On the left, click **Build & Release**.
5. On the right, click the **Run workflow** button.
6. In the **Version** box, type `0.2.0`.
7. Click the green **Run workflow** button.
8. Refresh the page after a few seconds. You'll see a run with a yellow dot (that means it's working).
9. Wait about 20 minutes. Go make a sandwich.

**You should see:** a green check mark ✅.
**If you see a red X ❌ instead:** click the run, click the step with the red X, take a screenshot (or copy the text), and send it to Claude.

---

## Step 9: Find your download page

1. Click the **Code** tab at the top of your repository.
2. On the right side, click **Releases**.
3. You should see **v0.2.0** with two files: a `.pkg` (Mac) and a `.zip` (Windows).
4. Copy the web address from your browser's address bar. That's your sharing link.

---

## Step 10: Test it like a stranger would

1. Download the `.pkg` file from your Releases page.
2. Double-click it. Click **Continue** → **Install**, and type your Mac password if it asks.
3. Copy and paste this into Terminal, then press Enter:

```
killall -9 AudioComponentRegistrar; echo "DONE - now open GarageBand"
```

4. Open GarageBand. On your guitar track, click **Plug-ins** → an empty slot → **Audio Units** → **PersonalPlugins** → **JerryTron**.
5. If you know someone with a Windows computer, have them try the `.zip`.

---

## Step 11: Share it

Post your link from Step 9. It looks like this, with your GitHub username:

`https://github.com/YOUR-USERNAME/JerryTron/releases/latest`

This link always points to the newest version.

---

## Later: putting out an update

1. When Claude gives you updated files, replace them in **Documents → JerryTron**.
2. Open GitHub Desktop. Bottom left, type a short note in the **Summary** box (like `Better sweep`).
3. Click **Commit to main**, then click **Push origin** at the top.
4. Do Step 8 again, but type a **bigger** version number than last time (`0.2.1`, then `0.2.2`, and so on).
   GarageBand only loads the new one if the number goes up.

---

## Optional: remove the old EnvTron III

Only if you don't want it anymore. Copy and paste this into Terminal, then press Enter:

```
rm -rf ~/Library/Audio/Plug-Ins/Components/"EnvTron III.component" ~/Library/Audio/Plug-Ins/VST3/"EnvTron III.vst3"; echo "REMOVED"
```

Any old GarageBand songs that used EnvTron III will lose that effect.
