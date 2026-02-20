#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <float.h>
#include <time.h> // Random seed (srand) icin eklendi

// Desteklenen Tensor Tipleri
typedef enum {
    TENSOR_TYPE_FLOAT32, // 4 Byte
    TENSOR_TYPE_INT8     // 1 Byte (Quantized)
} TensorType;

// Dinamik Tensor Yapisi
typedef struct {
    int rows;           // Satir Sayisi
    int cols;           // Sutun Sayisi
    int size;           // Toplam Eleman Sayisi (rows * cols)
    TensorType type;    // Veri Tipi (Float32 veya Int8)
    
    // Quantization Parametreleri
    float scale;
    int32_t zero_point;

    // Union: Bellekte ayni alani paylasan veri isaretcileri
    union {
        float* f32;     // Float veriler icin pointer
        int8_t* i8;     // Quantized (Int8) veriler icin pointer
    } data;

} Tensor;

// Tensor Olusturma Fonksiyonu
Tensor* create_float_tensor(int rows, int cols) {
    Tensor* t = (Tensor*)malloc(sizeof(Tensor));
    if (t == NULL) {
        printf("Tensor struct icin bellek hatasi!\n");
        exit(1);
    }
    
    t->rows = rows;
    t->cols = cols;
    t->size = rows * cols;
    t->type = TENSOR_TYPE_FLOAT32;
    t->scale = 1.0f;
    t->zero_point = 0;

    // Float icin bellek ayir (Heap)
    t->data.f32 = (float*)malloc(t->size * sizeof(float));
    
    if (t->data.f32 == NULL) {
        printf("Veri alani icin bellek hatasi!\n");
        free(t); // Struct'i da temizle
        exit(1);
    }
    return t;
}

// Tensore Rastgele Veri Doldurma
void fill_random_data(Tensor* t) {
    int i; // Degisken tanimi dongu disina alindi (C89 uyumlulugu)
    
    if (t->type != TENSOR_TYPE_FLOAT32) return;
    
    for (i = 0; i < t->size; i++) {
        // -5.0 ile +5.0 arasinda rastgele degerler
        float r = ((float)rand() / (float)(RAND_MAX)) * 10.0f - 5.0f;
        t->data.f32[i] = r;
    }
}

// Kuantizasyon Fonksiyonu: Float32 -> Int8 Donusumu
void quantize_tensor(Tensor* t) {
    // Degisken tanimlari en basa alindi (Hata onleyici)
    int i;
    float min_val = FLT_MAX;
    float max_val = -FLT_MAX;
    int8_t* new_data;
    
    if (t->type != TENSOR_TYPE_FLOAT32) {
        printf("Hata: Zaten Quantize edilmis veya gecersiz tip.\n");
        return;
    }

    printf("\n--- Quantization Islemi Basliyor (F32 -> INT8) ---\n");

    // 1. Min ve Max degerleri bul
    for (i = 0; i < t->size; i++) {
        if (t->data.f32[i] < min_val) min_val = t->data.f32[i];
        if (t->data.f32[i] > max_val) max_val = t->data.f32[i];
    }

    printf("Veri Araligi: Min: %.4f, Max: %.4f\n", min_val, max_val);

    // 2. Scale ve Zero Point Hesapla
    // Sifira bolunme hatasini onle (Eger butun degerler ayniysa)
    if (max_val == min_val) {
        t->scale = 1.0f;
        t->zero_point = 0;
    } else {
        t->scale = (max_val - min_val) / 255.0f;
        t->zero_point = (int32_t)round(-min_val / t->scale) - 128;
    }

    printf("Hesaplanan Parametreler -> Scale: %.6f, Zero Point: %d\n", t->scale, t->zero_point);

    // 3. Yeni Int8 bellegi ayir
    new_data = (int8_t*)malloc(t->size * sizeof(int8_t));
    if (new_data == NULL) {
        printf("Quantization sirasinda bellek hatasi!\n");
        return;
    }

    // 4. Donusumu uygula
    for (i = 0; i < t->size; i++) {
        float val = t->data.f32[i];
        // Formul: q = round(x / S + Z)
        // Clamp islemi (-128 ile 127 arasina sikistir)
        int32_t q_val = (int32_t)round(val / t->scale) + t->zero_point;
        
        if (q_val < -128) q_val = -128;
        if (q_val > 127) q_val = 127;

        new_data[i] = (int8_t)q_val;
    }

    // 5. Eski Float bellegini serbest birak (MEMORY SAVING!)
    // Union kullandigimiz icin eski pointer'i serbest birakip yenisini bagliyoruz
    free(t->data.f32);

    // 6. Pointer'i guncelle ve tipi degistir
    t->data.i8 = new_data;
    t->type = TENSOR_TYPE_INT8;
    
    printf("Bellek Optimize Edildi: 32-bit Float dizisi silindi, 8-bit Int dizisi aktif.\n");
}

// Tensor Yazdirma (Debug)
void print_tensor_info(Tensor* t) {
    int i; // Degisken tanimi basa alindi
    int limit = (t->size > 5 ? 5 : t->size);

    printf("\n[Tensor Bilgisi]\n");
    printf("Boyut: %dx%d (%d eleman)\n", t->rows, t->cols, t->size);
    
    if (t->type == TENSOR_TYPE_FLOAT32) {
        printf("Tip: FLOAT32 (4 Byte/eleman)\n");
        printf("Toplam Veri Boyutu: %lu Byte\n", t->size * sizeof(float));
        printf("Ornek Veriler: ");
        for(i = 0; i < limit; i++) printf("%.2f, ", t->data.f32[i]);
    } else {
        printf("Tip: INT8 (1 Byte/eleman) [QUANTIZED]\n");
        printf("Toplam Veri Boyutu: %lu Byte\n", t->size * sizeof(int8_t));
        printf("Scale: %.5f, ZP: %d\n", t->scale, t->zero_point);
        printf("Ornek Ham Veriler (Int8): ");
        for(i = 0; i < limit; i++) printf("%d, ", t->data.i8[i]);
        
        printf("\nDe-Quantized (Tahmini) Degerler: ");
        for(i = 0; i < limit; i++) {
            float recovered = t->scale * (t->data.i8[i] - t->zero_point);
            printf("%.2f, ", recovered);
        }
    }
    printf("\n------------------------------------------------\n");
}

// Temizlik
void free_tensor(Tensor* t) {
    if (t == NULL) return;

    if (t->type == TENSOR_TYPE_FLOAT32) {
        free(t->data.f32);
    } else {
        free(t->data.i8);
    }
    free(t);
    printf("\nTum bellek temizlendi.\n");
}

int main() {
    // Rastgele sayi ureteci baslat (Her calistirmada farkli sayilar icin)
    srand(time(NULL));

    printf("TinyML Tensor Yonetim Sistemi Baslatiliyor...\n");

    // 1. Buyuk bir yapay sinir agi katmanini simule et
    Tensor* layer1 = create_float_tensor(10, 10);
    fill_random_data(layer1);

    // 2. Orijinal Halini Goster
    print_tensor_info(layer1);

    // 3. Modeli "Deploy" asamasina hazirla -> Quantization Yap
    quantize_tensor(layer1);

    // 4. Sikistirilmis Halini Goster
    print_tensor_info(layer1);

    // 5. Temizlik
    free_tensor(layer1);

    return 0;
}
