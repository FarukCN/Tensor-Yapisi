#include <stdio.h>
#include <stdlib.h>
#include <stdint.h> 
#include <math.h>

// 1. VERI YAPILARI
typedef enum { 
    TYPE_F32,   
    TYPE_I8,     
} TensorType;   

typedef struct {
    TensorType type; 
    uint32_t length; 
    float scale;     
    int8_t zero_point;  
    union {
        float* f32_ptr; 
        int8_t* i8_ptr; 
        void* raw_ptr; 
    } data;
} TinyTensor;

// 2. FONKSÝYONLAR

TinyTensor create_tensor(TensorType type, uint32_t length) { 
    TinyTensor t; 
    t.type = type; 
    t.length = length;
    size_t element_size = (type == TYPE_F32) ? 4 : 1; 
    t.data.raw_ptr = malloc(length * element_size); 
    
    if(t.data.raw_ptr == NULL) { 
        printf("Hata: Bellek yetersiz!\n");
        exit(1);
    }
    return t;
}


// Dönüþtürme iþlemi--------------------------------------------
void quantize(float* input, TinyTensor* output) {   
    uint32_t j;
    float min_val = input[0], max_val = input[0]; 

    for(j = 0; j < output->length; j++) {
        if(input[j] < min_val) min_val = input[j];
        if(input[j] > max_val) max_val = input[j];
    }

    output->scale = (max_val - min_val) / 255.0f;
    if(output->scale == 0) output->scale = 1.0f; 
    
    output->zero_point = (int8_t)((-min_val / output->scale) - 128); 

    for(j = 0; j < output->length; j++) { 
        int32_t q = (int32_t)roundf(input[j] / output->scale) + output->zero_point; 
        if (q > 127) q = 127; 
        if (q < -128) q = -128;
        output->data.i8_ptr[j] = (int8_t)q; 
    }
}

// 3. ANA PROGRAM
int main() {
    uint32_t n, k; 
    printf("===========================================\n");
    printf("   TinyML: Dinamik Tensor ve Nicemleme Demo\n");
    printf("===========================================\n");
    
    printf("\n[Sistem] Islenecek veri adedini girin: ");
    if(scanf("%u", &n) != 1) return 1;

    float* inputs = (float*)malloc(n * sizeof(float));
    
    printf("\n[Veri Girisi] Lutfen float degerleri giriniz:\n");
    for(k = 0; k < n; k++) {
        printf(" -> %u. Eleman: ", k + 1);
        scanf("%f", &inputs[k]);
    }

    // Tensörlerin Hazýrlanmasý
    TinyTensor f32_t = create_tensor(TYPE_F32, n);
    TinyTensor i8_t = create_tensor(TYPE_I8, n);

    // F32 tensörüne orijinal verileri yükle
    for(k = 0; k < n; k++) {
        f32_t.data.f32_ptr[k] = inputs[k];
    }

    // Nicemleme Ýþlemi (Quantization)
    quantize(inputs, &i8_t);

    // --- MÜHENDÝSLÝK VE BELLEK ANALÝZ RAPORU ---
    printf("\n\n>>>> BELLEK ANALIZ RAPORU <<<<\n");
    printf("-------------------------------------------\n");
    printf("Islem Yapilan Eleman Sayisi : %u Adet\n", n);
    printf("Standart Bellek (Float32)   : %u Byte\n", n * 4);
    printf("Sikistirilmis Bellek (Int8) : %u Byte\n", n * 1);
    printf("Saglanan Bellek Tasarrufu   : %%%.2f\n", 75.0f);
    printf("-------------------------------------------\n");
    printf("[Durum] Bellek optimizasyonu basariyla tamamlandi.\n");
    printf("===========================================\n");

    // Temizlik
    free(inputs);
    free(f32_t.data.raw_ptr);
    free(i8_t.data.raw_ptr);

    printf("\nCikis yapmak icin Enter'a iki kez basin...");
    fflush(stdin);
    getchar();
    getchar();

    return 0;
}
