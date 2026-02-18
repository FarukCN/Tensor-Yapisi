# Tensor-Yapisi
Bu proje, RAM ve işlem gücü kısıtlı mikrodenetleyiciler (Arduino, ESP32, STM32 vb.) üzerinde yapay zeka modellerini verimli bir şekilde çalıştırabilmek amacıyla geliştirilmiş düşük seviyeli (primitive) bir tensör kütüphanesidir. Standart 32-bit (Float) veri dizilerini, mühendislik yaklaşımlarıyla 8-bit (Integer) formatına sıkıştırarak bellek kullanımında %75 oranında tasarruf sağlar.

 Teknik Bileşenler ve Araçlar
1. Agentic Kodlama ve Dil Modeli
Bu projenin mimari tasarımı ve hata ayıklama süreçleri, Gemini 3 Flash dil modeli ile "Agentic Kodlama" prensipleri çerçevesinde gerçekleştirilmiştir. Model; bellek optimizasyonu, union yapısı kurgusu ve işaretçi aritmetiği konularında teknik bir asistan olarak kullanılmıştır.

2. IDE ve Geliştirme Ortamı
Proje, Dev-C++ (GCC Derleyicisi) üzerinde geliştirilmiş ve test edilmiştir. Gömülü sistem mimarisine yakınlığı nedeniyle standart C kütüphaneleri (stdint.h, stdlib.h) tercih edilmiştir.

3. Dinamik Veri Yapısı: TinyTensor
Tensör yapısı, esnekliği artırmak adına Tagged Union mimarisiyle tasarlanmıştır:
Enum (TensorType): Tensörün o anki tipini (F32 veya I8) takip eden etiket.
Union (Data): Aynı bellek adresini paylaşan farklı veri tipi işaretçileri (float*, int8_t*). Bu sayede fazladan RAM harcanmadan tip dönüşümü sağlanır.
Dinamik Bellek: malloc ile çalışma zamanında ihtiyaca göre bellek tahsisi yapılır.
