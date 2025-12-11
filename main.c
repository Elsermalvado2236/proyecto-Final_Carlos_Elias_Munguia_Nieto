/* registro_escolar.c
   Sistema básico de registro escolar
   - Cupo por curso: 15 alumnos
   - Nota aprobatoria mínima: 7.0
   - Solo se pueden inscribir alumnos registrados
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_ALUMNOS_REG 200
#define MAX_CURSOS 50
#define MAX_ALUMNOS_POR_CURSO 15
#define MATRICULA_LEN 15
#define NOMBRE_LEN 30
#define APELLIDO_LEN 30
#define CURSO_NOMBRE_LEN 30
#define PROFESOR_LEN 50
#define APROBADO_MIN 7.0f

/* Estructuras (con nombres de campos) */
typedef struct {
    char matricula[MATRICULA_LEN];
    char nombre[NOMBRE_LEN];
    char apellido_p[APELLIDO_LEN];
    char apellido_m[APELLIDO_LEN];
    float calificacion; /* se usa cuando se inserta dentro de un curso */
} Alumno;

typedef struct {
    char nombre[CURSO_NOMBRE_LEN];
    char profesor[PROFESOR_LEN];
    int clave;
    int total_inscritos;
    Alumno alumnos[MAX_ALUMNOS_POR_CURSO];
} Curso;

/* Bases de datos en memoria */
Alumno alumnos_registrados[MAX_ALUMNOS_REG];
int total_alumnos_reg = 0;

Curso cursos[MAX_CURSOS];
int total_cursos = 0;

/* --- entrada --- */
void limpiar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void leer_cadena(const char *prompt, char *dest, int maxlen) {
    printf("%s", prompt);
    if (fgets(dest, maxlen, stdin) == NULL) {
        dest[0] = '\0';
        return;
    }

    size_t ln = strlen(dest);
    if (ln > 0 && dest[ln-1] == '\n') dest[ln-1] = '\0';
}

/* Convierte cadena a mayúsculas para comparaciones de matricula/claves si se desea */
void strtoupper(char *s) {
    for (; *s; ++s) *s = toupper((unsigned char)*s);
}

/* --- Operaciones con alumnos registrados --- */
int buscar_indice_alumno_reg(const char *matricula) {
    for (int i = 0; i < total_alumnos_reg; ++i) {
        if (strcmp(alumnos_registrados[i].matricula, matricula) == 0) return i;
    }
    return -1;
}

void registrar_alumno() {
    if (total_alumnos_reg >= MAX_ALUMNOS_REG) {
        printf("No se puede registrar más alumnos (límite alcanzado: %d).\n", MAX_ALUMNOS_REG);
        return;
    }

    Alumno a;
    printf("Registrar nuevo alumno:\n");
    leer_cadena(" Matrícula: ", a.matricula, MATRICULA_LEN);
    if (strlen(a.matricula) == 0) { printf(" Matrícula inválida.\n"); return; }
    if (buscar_indice_alumno_reg(a.matricula) != -1) {
        printf(" Ya existe un alumno con esa matrícula.\n");
        return;
    }
    leer_cadena(" Nombre: ", a.nombre, NOMBRE_LEN);
    leer_cadena(" Apellido paterno: ", a.apellido_p, APELLIDO_LEN);
    leer_cadena(" Apellido materno: ", a.apellido_m, APELLIDO_LEN);
    a.calificacion = 0.0f; /* sin calificación inicial en registro general */

    alumnos_registrados[total_alumnos_reg++] = a;
    printf(" Alumno registrado correctamente.\n");
}

void listar_alumnos_registrados() {
    if (total_alumnos_reg == 0) {
        printf("No hay alumnos registrados.\n");
        return;
    }
    printf("Lista de alumnos registrados (%d):\n", total_alumnos_reg);
    for (int i = 0; i < total_alumnos_reg; ++i) {
        Alumno *a = &alumnos_registrados[i];
        printf(" %d) %s %s %s  (Matrícula: %s)\n",
               i+1, a->nombre, a->apellido_p, a->apellido_m, a->matricula);
    }
}

/* --- Operaciones con cursos --- */
int buscar_indice_curso_por_clave(int clave) {
    for (int i = 0; i < total_cursos; ++i) if (cursos[i].clave == clave) return i;
    return -1;
}

void dar_alta_curso() {
    if (total_cursos >= MAX_CURSOS) {
        printf("No se pueden dar de alta más cursos (límite alcanzado: %d).\n", MAX_CURSOS);
        return;
    }
    Curso c;
    char buf[64];
    printf("Dar de alta nuevo curso:\n");
    leer_cadena(" Nombre del curso: ", c.nombre, CURSO_NOMBRE_LEN);
    leer_cadena(" Profesor: ", c.profesor, PROFESOR_LEN);
    printf(" Clave numérica del curso: ");
    if (fgets(buf, sizeof(buf), stdin) == NULL) { printf("Clave inválida.\n"); return; }
    c.clave = atoi(buf);
    if (c.clave == 0) { printf("Clave inválida (no puede ser 0).\n"); return; }
    if (buscar_indice_curso_por_clave(c.clave) != -1) {
        printf("Ya existe un curso con esa clave.\n");
        return;
    }
    c.total_inscritos = 0;
    /* inicializar lista de alumnos si se desea (no necesario) */
    cursos[total_cursos++] = c;
    printf(" Curso creado correctamente.\n");
}

void listar_cursos() {
    if (total_cursos == 0) {
        printf("No hay cursos registrados.\n");
        return;
    }
    printf("Cursos (%d):\n", total_cursos);
    for (int i = 0; i < total_cursos; ++i) {
        Curso *c = &cursos[i];
        printf(" Clave: %d  Nombre: %s  Profesor: %s  Inscritos: %d\n",
               c->clave, c->nombre, c->profesor, c->total_inscritos);
    }
}

/* --- Inscripción: solo alumnos registrados --- */
bool alumno_esta_inscrito_en_curso(Curso *c, const char *matricula) {
    for (int i = 0; i < c->total_inscritos; ++i) {
        if (strcmp(c->alumnos[i].matricula, matricula) == 0) return true;
    }
    return false;
}

void inscribir_alumno_en_curso() {
    char matricula[MATRICULA_LEN];
    char buf[64];
    int clave;

    printf("Inscribir alumno en curso:\n");
    leer_cadena(" Matrícula del alumno: ", matricula, MATRICULA_LEN);
    int idxAluno = buscar_indice_alumno_reg(matricula);
    if (idxAluno == -1) {
        printf(" El alumno con matrícula '%s' no está registrado. Regístrelo primero.\n", matricula);
        return;
    }

    printf(" Clave del curso: ");
    if (fgets(buf, sizeof(buf), stdin) == NULL) { printf("Clave inválida.\n"); return; }
    clave = atoi(buf);
    int idxCurso = buscar_indice_curso_por_clave(clave);
    if (idxCurso == -1) {
        printf(" Curso con clave %d no existe.\n", clave);
        return;
    }

    Curso *c = &cursos[idxCurso];
    if (c->total_inscritos >= MAX_ALUMNOS_POR_CURSO) {
        printf(" El curso está lleno (cupo máximo %d).\n", MAX_ALUMNOS_POR_CURSO);
        return;
    }
    if (alumno_esta_inscrito_en_curso(c, matricula)) {
        printf(" El alumno ya está inscrito en ese curso.\n");
        return;
    }

    /* Copiar datos del registro al curso y pedir calificación inicial (opcional) */
    Alumno a = alumnos_registrados[idxAluno];

    printf(" Ingrese calificación del alumno en este curso (0-10): ");
    if (fgets(buf, sizeof(buf), stdin) == NULL) { a.calificacion = 0.0f; }
    else a.calificacion = atof(buf);

    c->alumnos[c->total_inscritos++] = a;
    printf(" Alumno inscrito correctamente en el curso '%s' (clave %d).\n", c->nombre, c->clave);
}

/* Actualizar calificación de un alumno en un curso */
void actualizar_calificacion() {
    char matricula[MATRICULA_LEN];
    char buf[64];
    int clave;

    printf("Actualizar calificación de alumno en un curso:\n");
    leer_cadena(" Matrícula del alumno: ", matricula, MATRICULA_LEN);
    printf(" Clave del curso: ");
    if (fgets(buf, sizeof(buf), stdin) == NULL) { printf("Clave inválida.\n"); return; }
    clave = atoi(buf);
    int idxCurso = buscar_indice_curso_por_clave(clave);
    if (idxCurso == -1) { printf(" Curso no encontrado.\n"); return; }
    Curso *c = &cursos[idxCurso];

    for (int i = 0; i < c->total_inscritos; ++i) {
        if (strcmp(c->alumnos[i].matricula, matricula) == 0) {
            printf(" Calificación actual: %.2f\n", c->alumnos[i].calificacion);
            printf(" Nueva calificación (0-10): ");
            if (fgets(buf, sizeof(buf), stdin) == NULL) { printf("Entrada inválida.\n"); return; }
            c->alumnos[i].calificacion = atof(buf);
            printf(" Calificación actualizada.\n");
            return;
        }
    }
    printf(" El alumno no está inscrito en ese curso.\n");
}

/* Listar alumnos de un curso */
void listar_alumnos_por_curso() {
    char buf[64];
    int clave;
    printf("Listar alumnos de un curso:\n");
    printf(" Clave del curso: ");
    if (fgets(buf, sizeof(buf), stdin) == NULL) { printf("Clave inválida.\n"); return; }
    clave = atoi(buf);
    int idxCurso = buscar_indice_curso_por_clave(clave);
    if (idxCurso == -1) { printf(" Curso no encontrado.\n"); return; }
    Curso *c = &cursos[idxCurso];

    if (c->total_inscritos == 0) {
        printf(" No hay alumnos inscritos en '%s'.\n", c->nombre);
        return;
    }
    printf("Alumnos inscritos en '%s' (clave %d):\n", c->nombre, c->clave);
    for (int i = 0; i < c->total_inscritos; ++i) {
        Alumno *a = &c->alumnos[i];
        printf(" %d) %s %s %s | Matrícula: %s | Calificación: %.2f\n",
               i+1, a->nombre, a->apellido_p, a->apellido_m, a->matricula, a->calificacion);
    }
}

/* Promedio de calificaciones de un curso */
void promedio_curso() {
    char buf[64];
    int clave;
    printf("Promedio de calificaciones de un curso:\n");
    printf(" Clave del curso: ");
    if (fgets(buf, sizeof(buf), stdin) == NULL) { printf("Clave inválida.\n"); return; }
    clave = atoi(buf);
    int idxCurso = buscar_indice_curso_por_clave(clave);
    if (idxCurso == -1) { printf(" Curso no encontrado.\n"); return; }
    Curso *c = &cursos[idxCurso];

    if (c->total_inscritos == 0) {
        printf(" No hay calificaciones para calcular promedio.\n");
        return;
    }
    float suma = 0.0f;
    for (int i = 0; i < c->total_inscritos; ++i) suma += c->alumnos[i].calificacion;
    float prom = suma / c->total_inscritos;
    printf(" Promedio del curso '%s' (clave %d): %.2f\n", c->nombre, c->clave, prom);
}

/* Generar boleta de un estudiante (mostrar cursos donde está inscrito y su calificación) */
void generar_boleta() {
    char matricula[MATRICULA_LEN];
    printf("Generar boleta de un alumno:\n");
    leer_cadena(" Matrícula del alumno: ", matricula, MATRICULA_LEN);
    int idxReg = buscar_indice_alumno_reg(matricula);
    if (idxReg == -1) { printf(" Alumno no registrado.\n"); return; }

    printf(" Boleta del alumno: %s %s %s (Matrícula: %s)\n",
           alumnos_registrados[idxReg].nombre,
           alumnos_registrados[idxReg].apellido_p,
           alumnos_registrados[idxReg].apellido_m,
           alumnos_registrados[idxReg].matricula);

    bool encontrado = false;
    for (int i = 0; i < total_cursos; ++i) {
        Curso *c = &cursos[i];
        for (int j = 0; j < c->total_inscritos; ++j) {
            if (strcmp(c->alumnos[j].matricula, matricula) == 0) {
                encontrado = true;
                printf("  Curso: %s (Clave %d) | Profesor: %s | Calificación: %.2f | %s\n",
                       c->nombre, c->clave, c->profesor, c->alumnos[j].calificacion,
                       (c->alumnos[j].calificacion >= APROBADO_MIN ? "APROBADO" : "REPROBADO"));
            }
        }
    }
    if (!encontrado) printf(" El alumno no está inscrito en ningún curso.\n");
}

/* Curso con mayor número de aprobados */
void curso_mas_aprobados() {
    if (total_cursos == 0) {
        printf("No hay cursos registrados.\n");
        return;
    }
    int mejor_idx = -1;
    int mejor_aprobados = -1;
    for (int i = 0; i < total_cursos; ++i) {
        int cont = 0;
        for (int j = 0; j < cursos[i].total_inscritos; ++j)
            if (cursos[i].alumnos[j].calificacion >= APROBADO_MIN) cont++;
        if (cont > mejor_aprobados) {
            mejor_aprobados = cont;
            mejor_idx = i;
        }
    }
    if (mejor_idx == -1 || mejor_aprobados == 0) {
        printf("Ningún curso tiene aprobados (o no hay inscritos).\n");
        return;
    }
    Curso *c = &cursos[mejor_idx];
    printf("Curso con más aprobados: '%s' (clave %d) con %d aprobados.\n",
           c->nombre, c->clave, mejor_aprobados);
}

/* Menú principal */
void mostrar_menu() {
    printf("\n--- Sistema de Registro Escolar ---\n");
    printf("1) Registrar alumno\n");
    printf("2) Dar de alta curso\n");
    printf("3) Inscribir alumno a curso\n");
    printf("4) Actualizar calificación de alumno en curso\n");
    printf("5) Listar alumnos registrados\n");
    printf("6) Listar cursos\n");
    printf("7) Listar alumnos por curso\n");
    printf("8) Promedio de un curso\n");
    printf("9) Generar boleta de alumno\n");
    printf("10) Curso con más aprobados\n");
    printf("0) Salir\n");
    printf("-----------------------------------\n");
    printf("Elija una opción: ");
}

int main() {
    char opcion_buf[8];
    int opcion = -1;

    while (1) {
        mostrar_menu();
        if (fgets(opcion_buf, sizeof(opcion_buf), stdin) == NULL) break;
        opcion = atoi(opcion_buf);
        switch (opcion) {
            case 1: registrar_alumno(); break;
            case 2: dar_alta_curso(); break;
            case 3: inscribir_alumno_en_curso(); break;
            case 4: actualizar_calificacion(); break;
            case 5: listar_alumnos_registrados(); break;
            case 6: listar_cursos(); break;
            case 7: listar_alumnos_por_curso(); break;
            case 8: promedio_curso(); break;
            case 9: generar_boleta(); break;
            case 10: curso_mas_aprobados(); break;
            case 0: printf("Saliendo...\n"); exit(0);
            default: printf("Opción inválida.\n"); break;
        }
    }
    return 0;
}
