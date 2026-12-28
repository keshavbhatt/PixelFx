## Install or update

### Linux: Snap Store

[![Get it from the Snap Store](https://snapcraft.io/static/images/badges/en/snap-store-black.svg)](https://snapcraft.io/pixelfx)

```sh
sudo snap install pixelfx      # install
sudo snap refresh pixelfx      # update now (snaps also update by themselves)
```

### Linux: Flathub

[![Get it on Flathub](https://flathub.org/api/badge?locale=en)](https://flathub.org/apps/com.ktechpit.pixelfx)

```sh
flatpak install flathub com.ktechpit.pixelfx      # install
flatpak update com.ktechpit.pixelfx               # update
```

A new version reaches Flathub a little after this release.

### Linux: AppImage

Download `pixelfx-${VERSION}-x86_64.AppImage` below, then:

```sh
chmod +x pixelfx-${VERSION}-x86_64.AppImage
./pixelfx-${VERSION}-x86_64.AppImage
```

It needs nothing installed and runs on x86_64 distributions from 2022 on. To update, download
the file of the new release and delete the old one; your settings, looks and presets stay.
`sha256sum -c pixelfx-${VERSION}-x86_64.AppImage.sha256` checks the download.

### Windows: Microsoft Store

[Get PixelFx from the Microsoft Store](https://apps.microsoft.com/detail/9P568SPSKG2C?mode=direct)
(Windows 10 and 11, x64). The Store installs it and keeps it up to date; to update now, open
Library in the Store and choose Get updates.
