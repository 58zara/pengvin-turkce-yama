# PengVIn Türkçe Yama (`tr_yama`)

**Release Link:** [En Güncel Sürüm (Latest)](https://github.com/58zara/pengvin-turkce-yama/releases/latest)

Linux üzerinde PengVIn framework'ü ile çalışan GTA VI için runtime Türkçe yama modudur. Orijinal oyun dosyalarını değiştirmez; bellek üzerinden metin pointer'larını (`+0x08` / `q[1]`) güvenli bir şekilde güncelleyerek çevirileri uygular.

## Kurulum (Hazır Paket)

1. Yukarıdaki **Release Link** üzerinden güncel **`tr_yama.zip`** dosyasını indirin.
2. Arşivi çıkarın ve **`tr_yama`** klasörünü doğrudan şu dizine kopyalayın:
   `~/.local/share/PengVIn/mods/tr_yama/`
3. PengVIn Launcher üzerinden oyunu **Play with mods** seçeneğiyle başlatın.

## Kaynak Koddan Derlemek İsteyenler İçin

Sisteminizde `g++` ve PengVIn SDK başlık dosyaları kuruluysa, iki başlık dizinini de (`pengvin_mod.hpp` ve `pengvin_mod.h`) dahil ederek derleyin:

```bash
cd ~/.local/share/PengVIn/mods/tr_yama

g++ -std=c++17 -O2 -fPIC -shared \
  -fvisibility=hidden -fvisibility-inlines-hidden \
  -fno-gnu-unique -Wl,-z,defs,-z,now,-z,relro \
  -I$HOME/.local/share/PengVIn/build/crates/pengvin-mod/include \
  -I$HOME/.local/share/PengVIn/build/mods/sdk/include \
  tr_yama.cpp -o libtr_yama.so
  ```
  
--

(Eğer tr_yama.cpp dosyası farklı bir klasördeyse — örn. src/tr_yama.cpp — sondaki dosya yolunu buna göre güncelleyin.)
Kaldırma

Yamayı kaldırmak için ~/.local/share/PengVIn/mods/tr_yama klasörünü silmeniz yeterlidir.

--

Değişiklik Günlüğü (Changelog)
v1.0.2

    Çeviri Güncellemesi: Orijinal gta6-tr-yama v1.0.2 sürümündeki 729 çeviri düzeltmesi PengVIn uyumlu şekilde aktarıldı.
    Türkçe Karakter Düzeltmesi (#1): apply_safe_font çağrısı kaldırılarak ğ, ş, ı, İ, ö, ü, ç harflerinin İngilizce karşılıklarına dönüştürülmeden oyunun kendi fontuyla doğal ve sorunsuz görüntülenmesi sağlandı (katkısı için @kutukcu'ya teşekkürler).
    Derleme Dökümantasyonu: PengVIn 0.3.1 için pengvin_mod.h ve pengvin_mod.hpp başlık dosyası yolları güncellendi.

v1.0.1

    Orijinal gta6-tr-yama çeviri dosyaları PengVIn uyumlu şekilde güncellendi.

Notlar ve Emeği Geçenler

    Çeviri .tsv dosyalarının asıl emeği orijinal Türkçe yama projesine aittir:
    https://github.com/emretascii/gta6-tr-yama
    Türkçe karakter desteği PR'ı: @kutukcu
    Bu sürümde PengVIn C++ hook yapısındaki donma/çökme sorunu iki aşamalı hook (0x3758453 + 0x375845b) ve struct içindeki +0x08 string pointer yaması ile giderilmiştir.

Yasal Uyarı

Bu depo yalnızca açık kaynak bir proxy yükleyici ve topluluk Türkçe çeviri metinlerini içerir; hiçbir Rockstar Games ikili dosyası, .rpf arşivi veya telifli oyun verisi barındırmaz.
Lisans: MIT

## Önerilen Grafik Ayarları (`.toml`)

Aşağıdaki ayar profili **CachyOS** üzerinde şu sistemle test edilmiştir:
- **CPU:** AMD Ryzen 5 7500F
- **GPU:** PowerColor RX 6800 16GB
- **RAM:** 16GB DDR5-6000

Ayar dosyasını [`pengvin-settings.toml`](pengvin-settings.toml) konumundan indirip PengVIn Launcher üzerinden içe aktararak (import) doğrudan kullanabilirsiniz. Farklı bir ekran kartı veya VRAM kapasitesine sahipseniz çözünürlük ve doku ayarlarını kendi sisteminize göre düzenlemeniz önerilir.
