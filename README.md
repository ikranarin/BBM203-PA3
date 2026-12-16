# Artifact Manager — AVL ve Red-Black Tree ile Kayıt Yönetim Sistemi (C++)

Arkeolojik eserleri ve bu eserlerle çalışan araştırmacıları yöneten, komut tabanlı bir C++ uygulaması. Sistemin çekirdeğinde **hiçbir hazır kütüphane veya STL kapsayıcısı kullanılmadan sıfırdan yazılmış iki dengeli ikili arama ağacı** bulunur:

- **AVL Tree** → eserler (anahtar: `artifactID`)
- **Red-Black Tree** → araştırmacılar (anahtar: `fullName`)

> Hacettepe Üniversitesi BBM203 dersi kapsamında geliştirilmiştir.

---

## Öne Çıkanlar

- **AVL Tree:** yükseklik takibi, denge faktörü hesabı, LL / RR / LR / RL rotasyonları ile ekleme ve silmede otomatik dengeleme
- **Red-Black Tree:** renk kuralları, `insertFixup` ve `deleteFixup` ile ekleme/silme sonrası dengeleme, sol/sağ rotasyonlar
- **Elle bellek yönetimi:** araştırmacıların atanmış eser listeleri dinamik dizilerle tutulur. Kopya kurucusu, atama operatörü ve yıkıcı (Rule of Three) uygulanmıştır.
- **İki ağaç arasında tutarlılık:** bir eser silindiğinde ya da bir araştırmacı çıkarıldığında, diğer ağaçtaki ilgili kayıtlar da güncellenir.
- **Bellek güvenliği:** örnek girdi AddressSanitizer ve UndefinedBehaviorSanitizer ile hatasız çalışmaktadır.

---

## Neden iki farklı ağaç?

| | AVL Tree | Red-Black Tree |
|---|---|---|
| Denge | Daha sıkı (yükseklik farkı ≤ 1) | Daha gevşek (en uzun yol ≤ 2 × en kısa yol) |
| Arama | Biraz daha hızlı | Hızlı |
| Ekleme / silme | Daha fazla rotasyon gerekebilir | Daha az rotasyon |
| Bu projede | Eserler — sık arama ve listeleme | Araştırmacılar — sık işe alma/çıkarma |

İki yapıda da arama, ekleme ve silme **O(log n)** zamanda çalışır.

---

## Komutlar

| Komut | Açıklama |
|---|---|
| `ADD_ARTIFACT <id> <isim> <nadirlik> <değer>` | AVL ağacına yeni eser ekler |
| `REMOVE_ARTIFACT <id>` | Eseri siler, atanmışsa araştırmacıdan da düşer |
| `HIRE_RESEARCHER <isim> <kapasite>` | Red-Black ağacına araştırmacı ekler |
| `FIRE_RESEARCHER <isim>` | Araştırmacıyı siler, eserlerini boşa çıkarır |
| `REQUEST <isim> <id>` | Eseri araştırmacıya atar (kapasite ve atama kontrolleriyle) |
| `RETURN <isim> <id>` | Tek bir eseri iade eder |
| `RETURN_ALL <isim>` | Araştırmacının tüm eserlerini iade eder |
| `RESEARCHER_LOAD <isim>` | Araştırmacının kaç eserle çalıştığını yazdırır |
| `MATCH_RARITY <eşik>` | Nadirliği eşiğe eşit veya büyük eserleri listeler |
| `PRINT_UNASSIGNED` | Atanmamış eserleri listeler |
| `PRINT_STATS` | Sistem istatistikleri ve ağaç dolaşımları (pre-order / post-order) |
| `CLEAR` | Her iki ağacı da temizler |

Bir eser her atandığında araştırma değeri `değer += nadirlik × kullanım_sayısı` kuralıyla güncellenir.

---

## Derleme ve Çalıştırma

**CMake ile:**
```bash
git clone https://github.com/ikranarin/BBM203-PA3.git
cd BBM203-PA3
cmake -S . -B build
cmake --build build
./build/artifact_manager examples/sample_input.txt
```

**Doğrudan g++ ile:**
```bash
g++ -std=c++11 -O2 *.cpp -o artifact_manager
./artifact_manager examples/sample_input.txt
```

Dosya verilmezse komutlar standart girdiden okunur.

---

## Örnek

Girdi ([`examples/sample_input.txt`](examples/sample_input.txt)):
```
ADD_ARTIFACT 50 GoldenMask 9 120
ADD_ARTIFACT 80 CrystalSkull 10 200
HIRE_RESEARCHER Ayse 2
REQUEST Ayse 50
REQUEST Ayse 80
REQUEST Ayse 70
MATCH_RARITY 7
...
```

Çıktı ([`examples/sample_output.txt`](examples/sample_output.txt)):
```
Artifact 50 assigned to Ayse.
Artifact 80 assigned to Ayse.
Error: Researcher Ayse is at full capacity.
=== MATCH_RARITY 7 ===
50 GoldenMask 9 129 ASSIGNED:Ayse
70 JadeAmulet 7 97 ASSIGNED:Zeynep
80 CrystalSkull 10 210 ASSIGNED:Ayse
...
```

---

## Proje Yapısı
```
BBM203-PA3/
├── main.cpp                 # Giriş noktası: dosyadan veya stdin'den komut okur
├── ArtifactManager.h/.cpp   # Komut ayrıştırma ve iki ağacın koordinasyonu
├── AVLTree.h/.cpp           # Eserler için AVL ağacı
├── RedBlackTree.h/.cpp      # Araştırmacılar için Red-Black ağacı
├── Artifact.h/.cpp          # Eser veri yapısı
├── Researcher.h/.cpp        # Araştırmacı veri yapısı (dinamik dizi)
├── examples/
│   ├── sample_input.txt
│   └── sample_output.txt
├── CMakeLists.txt
└── README.md
```

## Yazar
**İkra Narin Soran** — Hacettepe Üniversitesi Bilgisayar Mühendisliği
[GitHub](https://github.com/ikranarin) · [LinkedIn](https://www.linkedin.com/in/ikra-narin-soran-583341285)
