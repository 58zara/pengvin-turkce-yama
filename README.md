# PengVIn Türkçe Yama 1.0.1 (`tr_yama`)

**Release Link:** [https://github.com/58zara/pengvin-turkce-yama/releases/tag/1.0.0](https://github.com/58zara/pengvin-turkce-yama/releases/tag/1.0.0)

Linux üzerinde **PengVIn** framework'ü ile çalışan oyun için runtime Türkçe yama modudur. Orijinal oyun dosyalarını değiştirmez; bellek üzerinden metin pointer'larını (`+0x08` / `q[1]`) güvenli bir şekilde güncelleyerek çevirileri uygular.

---

## Kurulum (Hazır Paket)

1. **Releases** sekmesinden güncel `tr_yama.zip` dosyasını indirin.
2. Arşivi çıkarın ve `tr_yama` klasörünü doğrudan şu dizine kopyalayın:

```text
~/.local/share/PengVIn/mods/tr_yama/
```

3. PengVIn Launcher'ı açın ve oyunu **Play with mods** seçeneğiyle başlatın.

---

## Kaynak Koddan Derlemek İsteyenler İçin

Sisteminizde `g++` ve PengVIn SDK başlık dosyaları kuruluysa:

```bash
cd ~/.local/share/PengVIn/mods/tr_yama
g++ -std=c++17 -O2 -fPIC -shared -fvisibility=hidden -fvisibility-inlines-hidden \
    -fno-gnu-unique -Wl,-z,defs,-z,now,-z,relro \
    -I$HOME/.local/share/PengVIn/build/crates/pengvin-mod/include \
    -I$HOME/.local/share/PengVIn/build/mods/sdk/include \
    src/tr_yama.cpp -o libtr_yama.so
```

---

## Kaldırma

Yamayı kaldırmak için `~/.local/share/PengVIn/mods/tr_yama` klasörünü silmeniz yeterlidir.

---

## Önerilen Grafik Ayarları (`.toml`)

Aşağıdaki ayar profili **CachyOS** üzerinde şu sistemle test edilmiştir:
- **CPU:** AMD Ryzen 5 7500F
- **GPU:** PowerColor RX 6800 16GB
- **RAM:** 16GB DDR5-6000

Ayar dosyasını [`pengvin-settings.toml`](pengvin-settings.toml) konumundan indirip PengVIn Launcher üzerinden içe aktararak (import) doğrudan kullanabilirsiniz. Farklı bir ekran kartı veya VRAM kapasitesine sahipseniz çözünürlük ve doku ayarlarını kendi sisteminize göre düzenlemeniz önerilir.

--
## Notlar ve Emeği Geçenler

- Çeviri `.tsv` dosyalarının asıl emeği orijinal [@emretascii](https://github.com/emretascii)'nin Türkçe yama projesine aittir.
- Bu sürümde PengVIn C++ hook yapısındaki donma/çökme sorunu iki aşamalı hook (`0x3758453` + `0x375845b`) ve struct içindeki `+0x08` string pointer yaması ile giderilmiştir.

---
Change 1.0.1:
https://github.com/emretascii/gta6-tr-yama/releases/tag/v1.0.2 ana çeviri dosyaları güncellendiği için pengVIn için uyumlu şekilde güncelleme yapılmıştır.
--
## Yasal Uyarı

Bu depo yalnızca açık kaynak bir proxy yükleyici ve topluluk Türkçe çeviri metinlerini içerir; hiçbir Rockstar Games ikili dosyası, `.rpf` arşivi veya telifli oyun verisi barındırmaz. Lisans: [MIT](LICENSE).
