TinyML Tensor Quantization Engine (C)
Bu proje, kaynak kısıtlı gömülü sistemler (Microcontrollers, IoT cihazları) için Yapay Sinir Ağı (Neural Network) modellerinin bellek kullanımını azaltmayı hedefleyen bir Tensor Yönetim ve Kuantizasyon simülasyonudur.

Standart 32-bit kayan noktalı sayıları (Float32), veri kaybını minimize ederek 8-bit tam sayılara (Int8) dönüştüren Post-Training Quantization (PTQ) tekniğini C dili ile implemente eder.

🚀 Özellikler
Dinamik Bellek Yönetimi: Tensor boyutları çalışma zamanında (runtime) belirlenir.

Union Tabanlı Veri Yapısı: Float ve Int8 verileri aynı bellek alanını paylaşarak (union) ekstra bellek tüketimini engeller.

Affine Quantization: Asimetrik kuantizasyon formülü kullanılarak Scale ve Zero Point parametreleri otomatik hesaplanır.

Bellek Tasarrufu: Kuantizasyon işlemi tamamlandığında Float verileri bellekten silinir, sadece Int8 verileri tutulur (4x sıkıştırma).

C89/C99 Uyumluluğu: Taşınabilir ve standart C kütüphaneleri kullanılarak yazılmıştır.

🧮 Matematiksel Altyapı
Bu proje, Float32 değerlerini Int8'e dönüştürmek için aşağıdaki doğrusal (affine) kuantizasyon formülünü kullanır:

q=clamp(round( 
S
x
​
 +Z),−128,127)
Burada:

x: Gerçek değer (Float32)

S (Scale): Ölçekleme faktörü ( 
255
Max−Min
​
 )

Z (Zero Point): Gerçek 0 değerinin tamsayı karşılığı

q: Kuantize edilmiş değer (Int8)

🛠 Kurulum ve Derleme
Bu proje herhangi bir harici kütüphane gerektirmez, sadece standart C derleyicisi (GCC, Clang vb.) yeterlidir.

1. Projeyi Klonlayın
Bash

git clone https://github.com/kullaniciadi/tinyml-quantization-c.git
cd tinyml-quantization-c
2. Derleme (GCC ile)
Matematik kütüphanesini bağlamak için -lm bayrağını kullanmayı unutmayın.

Bash

gcc main.c -o tensor_demo -lm
3. Çalıştırma
Bash

./tensor_demo
📊 Örnek Çıktı
Program çalıştığında, rastgele oluşturulan bir tensorun kuantizasyon öncesi ve sonrası bellek durumunu raporlar:

Plaintext

TinyML Tensor Yonetim Sistemi Baslatiliyor...

[Tensor Bilgisi]
Boyut: 10x10 (100 eleman)
Tip: FLOAT32 (4 Byte/eleman)
Toplam Veri Boyutu: 400 Byte
Ornek Veriler: -3.45, 1.20, 4.88, ...

--- Quantization Islemi Basliyor (F32 -> INT8) ---
Veri Araligi: Min: -4.9821, Max: 4.9503
Hesaplanan Parametreler -> Scale: 0.038951, Zero Point: -1
Bellek Optimize Edildi: 32-bit Float dizisi silindi, 8-bit Int dizisi aktif.

[Tensor Bilgisi]
Boyut: 10x10 (100 eleman)
Tip: INT8 (1 Byte/eleman) [QUANTIZED]
Toplam Veri Boyutu: 100 Byte
Scale: 0.03895, ZP: -1
Ornek Ham Veriler (Int8): -90, 30, 124, ...

De-Quantized (Tahmini) Degerler: -3.46, 1.21, 4.87, ...
------------------------------------------------
Tum bellek temizlendi.
🤝 Katkıda Bulunma
Bu proje eğitim amaçlıdır.

📄 Lisans
Bu proje MIT Lisansı ile lisanslanmıştır.
