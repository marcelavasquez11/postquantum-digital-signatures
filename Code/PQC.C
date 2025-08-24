#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/resource.h>  // Para medir uso recursos
#include <oqs/oqs.h>

// Función para leer archivo en memoria
void read_file(const char *filename, uint8_t **data, size_t *length) {
    FILE *f = fopen(filename, "rb");
    if (!f) { perror("fopen"); exit(1); }
    fseek(f, 0, SEEK_END);
    *length = ftell(f);
    fseek(f, 0, SEEK_SET);
    *data = malloc(*length);
    fread(*data, 1, *length, f);
    fclose(f);
}

// 🔧 Nueva función para capturar uso de CPU y memoria
void get_resource_usage(double *cpu_user, double *cpu_sys, long *memory_rss) {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    *cpu_user = usage.ru_utime.tv_sec + usage.ru_utime.tv_usec / 1e6;
    *cpu_sys  = usage.ru_stime.tv_sec + usage.ru_stime.tv_usec / 1e6;
    *memory_rss = usage.ru_maxrss;
}

double elapsed_time(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
}

int main() {
    const char *algorithm = "SPHINCS+-SHAKE-128s-simple"; 

//SPHINCS+-SHAKE-256s-simple
    OQS_SIG *sig = OQS_SIG_new(algorithm);
    if (!sig) {
        fprintf(stderr, "Algoritmo no disponible: %s\n", algorithm);
        return EXIT_FAILURE;
    }

     printf("Algoritmo: %s\n", algorithm);
    printf("Nivel NIST reclamado: %d\n", sig->claimed_nist_level);

    int seguridad_bits = -1;

    if (strstr(algorithm, "Falcon-512") != NULL) {
        seguridad_bits = 128;
    } else if (strstr(algorithm, "Falcon-1024") != NULL) {
        seguridad_bits = 256;
    } else if (strstr(algorithm, "Dilithium2") != NULL) {
        seguridad_bits = 128;
    } else if (strstr(algorithm, "Dilithium3") != NULL) {
        seguridad_bits = 192;
    } else if (strstr(algorithm, "Dilithium5") != NULL) {
        seguridad_bits = 256;
    } else if (strstr(algorithm, "SPHINCS+") != NULL) {
        if (strstr(algorithm, "128") != NULL) {
            seguridad_bits = 128;
        } else if (strstr(algorithm, "192") != NULL) {
            seguridad_bits = 192;
        } else if (strstr(algorithm, "256") != NULL) {
            seguridad_bits = 256;
        }
    }

    if (seguridad_bits != -1) {
        printf("Seguridad estimada: %d bits\n", seguridad_bits);
    } else {
        printf("⚠️ No se pudo determinar el nivel de seguridad en bits para este algoritmo.\n");
    }

    printf("Tamaño clave pública: %lu bytes\n", sig->length_public_key);
    printf("Tamaño clave secreta: %lu bytes\n", sig->length_secret_key);
    printf("Tamaño firma: %lu bytes\n", sig->length_signature);

    // Medir tiempo generación de claves
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    uint8_t *public_key = malloc(sig->length_public_key);
    uint8_t *secret_key = malloc(sig->length_secret_key);
    if (OQS_SIG_keypair(sig, public_key, secret_key) != OQS_SUCCESS) {
        fprintf(stderr, "Error generando claves\n");
        return EXIT_FAILURE;
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double keygen_time = elapsed_time(start, end);
    printf("Tiempo generación claves: %.6f s\n", keygen_time);

    // Leer mensaje
    uint8_t *message;
    size_t message_len;
    read_file("mensaje.txt", &message, &message_len);
    printf("Tamaño del mensaje: %lu bytes\n", message_len);

    // Medir tiempo firma
    uint8_t *signature = malloc(sig->length_signature);
    size_t signature_len;

    clock_gettime(CLOCK_MONOTONIC, &start);
    if (OQS_SIG_sign(sig, signature, &signature_len, message, message_len, secret_key) != OQS_SUCCESS) {
        fprintf(stderr, "Error al firmar\n");
        return EXIT_FAILURE;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double sign_time = elapsed_time(start, end);
    printf("Tiempo de firma: %.6f s\n", sign_time);

    // Verificar y medir tiempo
    clock_gettime(CLOCK_MONOTONIC, &start);
    int verify_result = OQS_SIG_verify(sig, message, message_len, signature, signature_len, public_key);
    clock_gettime(CLOCK_MONOTONIC, &end);
    double verify_time = elapsed_time(start, end);
    printf("Tiempo de verificación: %.6f s\n", verify_time);

    if (verify_result == OQS_SUCCESS) {
        printf("✅ Verificación exitosa\n");
    } else {
        printf("❌ Verificación fallida\n");
    }

    // 🔧 Obtener uso de recursos
    double cpu_user, cpu_sys;
    long memory_rss;
    get_resource_usage(&cpu_user, &cpu_sys, &memory_rss);
    printf("Consumo CPU user: %.6f s\n", cpu_user);
    printf("Consumo CPU sys:  %.6f s\n", cpu_sys);
    printf("Memoria residente (RSS): %ld KB\n", memory_rss);

    // 🔧 Guardar benchmark en archivo (incluye CPU y memoria)
    FILE *f = fopen("benchmark.csv", "a");
    if (f) {
        fseek(f, 0, SEEK_END);
        if (ftell(f) == 0) {
            // Encabezado si el archivo está vacío
           fprintf(f, "Algoritmo,NIST Nivel,Seguridad (bits),Tamaño Mensaje (bytes),Clave Pública (bytes),Clave Secreta (bytes),Firma (bytes),Tiempo Keygen (s),Tiempo Firma (s),Tiempo Verificación (s),CPU User (s),Memoria RSS (KB)\n");

        }

  fprintf(f, "%s,%d,%d,%lu,%lu,%lu,%lu,%.6f,%.6f,%.6f,%.6f,%ld\n",
    algorithm,
    sig->claimed_nist_level,
    seguridad_bits,
    message_len,
    sig->length_public_key,
    sig->length_secret_key,
    sig->length_signature,
    keygen_time,
    sign_time,
    verify_time,
    cpu_user,
    memory_rss
);

        fclose(f);
    } else {
        perror("Error abriendo benchmark.csv");
    }

    // Liberar memoria
    free(public_key);
    free(secret_key);
    free(message);
    free(signature);
    OQS_SIG_free(sig);

    return EXIT_SUCCESS;
}
