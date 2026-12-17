# Desktop apps: Frontend

This repo contains the frontend for [Desktop Editors](https://github.com/Euro-Office/DesktopEditors) which builds the program interface. [Desktop Editors](https://github.com/Euro-Office/DesktopEditors) is a free and open-source office suite that works offline on your Windows, Linux, and macOS computer. It offers maximum compatibility with Microsoft Office formats (DOCX, XLSX, PPTX) and allows you to connect to the cloud for real-time collaboration.

## **Why choose Desktop Editors? ✨**

* **✈️ Work offline, anytime:** Create and edit documents locally without needing an internet connection. Your work is always available on your machine.  
* **☁️ Connect to the cloud:** Integrate seamlessly with Seafile, ownCloud, Nextcloud and other platforms to co-author documents with your team in real time.  
* **📄 Unrivaled compatibility:** Enjoy flawless work with DOCX, XLSX, PPTX, and PDF files. We also support all other popular formats, including, ODT, ODS, ODP, CSV, etc.  
* **🛠️ All the tools you need:** Get a complete set of professional editing and formatting tools for creating stunning text documents, spreadsheets, and presentations.  
* **📝 More than just docs:** View, annotate, and convert PDF files. Create and fill out complex, interactive PDF forms. View and navigate diagrams right in the app.
* **🔒 Secure & private:** Protect your sensitive files with password encryption and digital signatures.  
* **🧩 Extendable with plugins:** Enhance your editing experience with a variety of built-in and third-party plugins like Doc2md, Draw.io, Highlight Code, and others.
* **🤖 AI integration:** Connect any AI model (local or cloud-based) for tasks like chatbot requests, translation, OCR, etc. Use AI agents to generate new files, list folder contents, preview file details without opening them in the editor, auto-fill forms with provided data, etc.

## **For developers: Building from source 👨‍💻**

This repository (`desktop-apps`) contains the frontend shell for the Desktop Editors. The core editing engine and conversion components are located in the main [DesktopEditors](https://github.com/Euro-Office/DesktopEditors) repository.

In a DesktopEditors checkout, `scripts/build.sh` (Linux, macOS) and `scripts/build.ps1` (Windows) build this repository against core. They download the prebuilt core for the `core` checkout when the build cache has it, and build core first otherwise, or when `core` has local changes. Options: `scripts/build.sh --help`, `Get-Help scripts\build.ps1`.

## Deployment settings

Administrators can preset some settings for all users of a computer (Windows and Linux):

| Key | Values | Effect |
|---|---|---|
| `DefaultSaveFormat` | `ODF` or `OOXML` | Format of new documents (`.odt`/`.ods`/`.odp` or `.docx`/`.xlsx`/`.pptx`) for users who have not picked one in Settings. Without it, new documents are OOXML. Forms are always PDF |
| `EnforceDefaultFormat` | `true`/`1` or `false`/`0` | With `true`, every user gets the system `DefaultSaveFormat` and can't change it in Settings |

Where to set them:

- Windows: values in `HKEY_LOCAL_MACHINE\SOFTWARE\Euro-Office\DesktopEditors` (`DefaultSaveFormat` as a string, `EnforceDefaultFormat` as a DWORD). A user's own choice is stored in `HKEY_CURRENT_USER\SOFTWARE\Euro-Office\DesktopEditors`
- Linux: in the `[General]` section of `/etc/xdg/euro-office/DesktopEditors.conf`, for example:

  ```ini
  [General]
  DefaultSaveFormat=ODF
  EnforceDefaultFormat=true
  ```

  A user's own choice is stored in `~/.config/euro-office/DesktopEditors.conf`

The format is resolved in this order: an enforced system format, the user's choice, the system `DefaultSaveFormat`, OOXML. Unknown values count as not set. The macOS app does not read these keys yet.

## Origin and licence

Desktop apps is based on the original ONLYOFFICE software developed by Ascensio System SIA ([ONLYOFFICE/desktop-apps](https://github.com/ONLYOFFICE/desktop-apps)). Euro-Office is not affiliated with, endorsed by, or sponsored by Ascensio System SIA. ONLYOFFICE is a trademark of Ascensio System SIA.

Desktop apps is licensed under the GNU Affero General Public License v3.0 (AGPL-3.0-only) with the additional terms under its Section 7 in [LICENSE](LICENSE): retention of notices and attribution, modification notices, legal notices in user interfaces, no trademark licence, and CC BY-SA 4.0 for non-code content. The changes made by the Euro-Office contributors are tracked in the git history, see `MODIFICATIONS.txt`.
