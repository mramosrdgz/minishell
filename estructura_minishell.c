minishell/
├── include/ 
│   └── minishell.h //#includes, estructuras principales y prototipos de funciones globales
├── src/
│   ├── main/
│   ├── lexer/ //convertir el texto del usuario en tokens. f(x) que leen char*, detección de símbolos especiales y manejo de comillas.
│   ├── parser/ //transformar los tokens en comandos (estructuras ejecutables). Creación de estructuras t_cmd, asociación de argumentos, detección de redirecciones y orden de ejecución.
│   ├── exec/ //ejecutar lo que el parser ha construido (fork, execve, waitpid, pipes, redireccioines y control de fds)
│   ├── builtin/ //implementa comandos internos sin execve.
│   ├── env/ //gestión de variables del entorno. Lista enlazada de env, convertir envp en lista, convertir lista en char ** y buscar, añadir y borrar variables.
│   ├── signals/ //manejo de señales del sistema (Ctrl +C, Ctrl+D, Ctrl+\, comportamiento diferente en shell principal que en hijo).
│   └── utils/ // funciones auxiliares. Manejo de strings, errores, memoria, helpers generales
├── libft/
├── Makefile


División del proyecto
Persona A - Tareas relacionadas con los aspectos internos del shell:
    - src/exec/: Implementar la ejecución de comandos y scripts (fork, execve, pipes, redirecciones, waitpid y gestión de descriptores de archivo (dup2, open)).
    - src/signals/: Manejo de señales (SIGINT, SIGQUIT, etc.) para el shell principal y los procesos hijos.
    - src/utils/: Crear funciones de ayuda reutilizables necesarias para otras tareas (manejo de strings, errores, gestor de memoria, etc.).

Persona B - Tareas relacionadas con el procesamiento y lógica del input:

    - src/lexer/: Construir el lexer que convierte el texto del input en tokens y maneja aspectos como comillas, caracteres especiales (|, ;, >, etc.) y errores léxicos.
    - src/parser/: Construir el parser que transforma los tokens en estructuras ejecutables (t_cmd), detecta redirecciones y gestiona el orden de ejecución.
    - src/env/: Gestionar las variables de entorno (implementación de listas enlazadas para el entorno y conversión con char** necesarias para execve).
    - src/builtin/: Implementar las funciones de los comandos internos (cd, export, echo, unset, etc.).

Puntos a trabajar en común

    - src/main/ para construir el bucle principal que orquesta las principales fases del shell: leer, tokenizar, parsear y ejecutar.
    - Normas y estilo de codificación: Estructuras comunes como t_cmd, las funciones y datos compartidos entre módulos.
    - Excepciones generales y errores: Manejo de entradas inválidas, señales que impactan múltiples módulos (como Ctrl+C en el parser o ejecución). Redirección de errores y mensajes estándar.


1. Fase de inicialización (común)
    - Acordar las estructuras principales (typedefs) y funciones globales, como:
        - La estructura para representar comandos (t_cmd)
        - Formatos intermedios de datos (ejemplo: char **envp para execve, tokens para el lexer/parser, estructuras enlazadas para el entorno).
        - Firmas de las funciones entre módulos (lexer, parser, exec, etc.).
    - Configurar el entorno del proyecto:
        - Crear el Makefile y asegurar que las dependencias se compilen correctamente.
        - Estandarizar la librería libft y definir en utils/ las funciones básicas necesarias para el lexer, parser y exec.