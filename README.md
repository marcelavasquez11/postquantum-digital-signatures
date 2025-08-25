# Comparación y Agrupamiento de Algoritmos Post-Cuánticos de Firma Digital para Aplicaciones Móviles, IoT y Servidores

Este repositorio contiene el código, resultados de pruebas y análisis generados durante la investigación y desarrollo del paper:

**"Comparación y Agrupamiento de Algoritmos Post-Cuánticos de Firma Digital para Aplicaciones Móviles, IoT y Servidores"**

El objetivo de este proyecto es evaluar y comparar algoritmos de firma digital post-cuánticos (PQ) en diferentes entornos de ejecución, analizando su rendimiento en dispositivos móviles, IoT y servidores, y posteriormente aplicar técnicas de clustering para agrupar los resultados por desempeño.

---

## 📂 Estructura del repositorio

- **`code/`** → Código en C utilizado para ejecutar los algoritmos post-cuánticos.
- **`benchmarks/`** → Resultados de las pruebas de benchmark por dispositivo
- **`averages/`** → Archivos con los promedios de las pruebas benchmark.
- **`clustering/`** → Archivos de RapidMiner con el análisis de agrupamiento por tipo de dispositivo.

---

## 🚀 Algoritmos evaluados

Este repositorio incluye la evaluación y comparación de algoritmos de firma digital post-cuánticos estandarizados por el NIST, con todas sus variantes principales.

### 🔹 ML-DSA (antes CRYSTALS-Dilithium, ahora estandarizado en FIPS 204)

ML-DSA es un esquema de firma digital basado en **lattices modulares**.  
Se evaluaron los siguientes parámetros oficiales:

- `ML-DSA-44` (antes **Dilithium2**) — Nivel de seguridad ≈ Categoría 2
- `ML-DSA-65` (antes **Dilithium3**) — Nivel de seguridad ≈ Categoría 3
- `ML-DSA-87` (antes **Dilithium5**) — Nivel de seguridad ≈ Categoría 5

### 🔹 Falcon (estandarizado en FIPS 205)

Falcon es un esquema de firma basado en **lattices NTRU**, con variantes normales y *padded* (rellenadas para evitar side-channels).  
Se evaluaron los siguientes parámetros:

- `Falcon-512`
- `Falcon-1024`
- `Falcon-padded-512`
- `Falcon-padded-1024`

### 🔹 SPHINCS+ (estandarizado en FIPS 206)

SPHINCS+ es un esquema de firma digital basado exclusivamente en **funciones hash**.  
Se evaluaron sus variantes en dos familias:

#### ✅ Variante **f** (*fast*): prioriza velocidad de firma/verificación
- `SPHINCS+-SHA2-128f-simple`
- `SPHINCS+-SHA2-192f-simple`
- `SPHINCS+-SHA2-256f-simple`
- `SPHINCS+-SHAKE-128f-simple`
- `SPHINCS+-SHAKE-192f-simple`
- `SPHINCS+-SHAKE-256f-simple`

#### ✅ Variante **s** (*small*): prioriza tamaño reducido de firma y claves
- `SPHINCS+-SHA2-128s-simple`
- `SPHINCS+-SHA2-192s-simple`
- `SPHINCS+-SHA2-256s-simple`
- `SPHINCS+-SHAKE-128s-simple`
- `SPHINCS+-SHAKE-192s-simple`
- `SPHINCS+-SHAKE-256s-simple`

---

## 📊 Resultados

Los resultados incluyen:

- Tiempos de generación de clave, firma, verificación y CPU user.
- Tamaños de clave pública, privada, firma y memoria RSS.
- Promedios de resultados por dispositivo.
- Agrupamiento (clustering) de algoritmos para cada escenario según desempeño mediante RapidMiner.



---

