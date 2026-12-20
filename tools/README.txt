SPELL SWORD PS VITA - GAME DATA PREPARATION
Requires Python 3.8+ and FFmpeg available on PATH.
Use your own verified Android 1.0.5 armeabi APK.
Windows PowerShell: py -3 prepare_spellsword.py "Spell_Sword_v1.0.5_armeabi.apk"
Linux/macOS: python3 prepare_spellsword.py "Spell_Sword_v1.0.5_armeabi.apk"
Run from the directory containing the script and APK, or supply full paths.
Copy the generated spellsword folder to ux0:data/ using VitaShell.
Do not overwrite an existing installation without backing up its save.
The script refuses existing output directories. No personal saves or cheats are included.
Only the exact tested APK SHA-256 is accepted; other builds are not verified.
