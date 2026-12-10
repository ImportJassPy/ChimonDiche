/*Chimon Diche - Versión Alpha 0.0.1D10*/
// * Librerias y compatibilidad:
    #include <stdio.h>
    #include <string.h>
    #include <time.h>
    #include <stdlib.h>
    #include <stdbool.h>
    #ifdef _WIN32
    void limpiar();
    void limpiar() {
    system("cls");
    }
    #include <windows.h>
    void dormir();
    void dormir() {
        Sleep(3000);
    }
    #else 
    void limpiar();
    void limpiar() {
    system("clear");
    }
    #include <unistd.h>
    void dormir();
    void dormir() {
        sleep(3);
    }
    #endif

    // * Declaración de constantes:
    #define ROJO "\033[91m"
    #define VERDE "\033[92m"
    #define BLANCO "\033[0m"
    #define LIN 11
    #define COL 43
    #define MAX 1000

    // * Prototipos:
    void gensec(int vecsec[], int nivel);
    void mostrar(int vecsec[], int nivel);
    void input(int vecusu[], int nivel);
    bool comparar(int vecsec[], int vecusu[], int nivel, bool continuar);
    void limpiarui();
    void limpiarbuffer();
    void menu1(int stars);
    int estrellas(int nivel, int stars, int record);

    // * Main:
    int main() {
    srand(time(NULL));
    int opc;
    int nivel = 1;
    int vecsec[MAX];
    int vecusu[MAX];
    int record = 0;
    int stars = 0;
    stars = estrellas(nivel, stars, record);
    bool continuar = true;
    do{
        limpiar();
        menu1(stars);
        scanf("%d",&opc);
        limpiarbuffer();
        switch(opc){
        case 1: 
        gensec(vecsec, nivel);
        mostrar(vecsec, nivel);
        input(vecusu, nivel);
        continuar = comparar(vecsec, vecusu, nivel, continuar);
        if (continuar == false) {
            if (nivel >= record) {
                record = nivel;
            }
            printf(ROJO "[X] - ¡Perdiste! Regresas al nivel 1 :( - [X]\n Record actual: %d \n" BLANCO, record);
            nivel = 1;
            stars = estrellas(nivel, stars, record);
            continuar = true;
            limpiarui();
        }
        else if (continuar == true) {
            printf(VERDE "¡Felicidades!\n Pasaste la ronda %d, ¡avanzaste al nivel %d!\n" BLANCO, nivel, nivel+1);
            if (nivel < MAX) {
                nivel ++;
            stars = estrellas(nivel, stars, record);
            }
            else {
                printf(VERDE "Completaste todos los niveles!!\n");
                nivel=1;
                stars = estrellas(nivel, stars, record);
            }
            
            dormir();
        }
        break;

        case 2: 
        limpiar();
        printf("Estas en el nivel: %d\n Record Actual: %d\n", nivel, record);
        limpiarui();
        break;


        default: 
        break;
        }
    } while(opc!=3); 
    }

    // * Funciones para el funcionamiento del juego:
    void gensec(int vecsec[], int nivel) {
    for (int i = 0; i< nivel; i++) {
        vecsec[i] = rand() % 11;
    }

    }

    void mostrar(int vecsec[], int nivel) {
    limpiar();
    printf("Nivel: %d\n", nivel);
    printf("¡Recuerda la secuencia!\n");
    for (int i= 0; i<nivel; i++) {
        dormir(); // Cambiar por un for según el doc de Liz.
        printf("%d\n", vecsec[i]);
        dormir(); // Cambiar por un for según el doc de Liz.
    }
    }

    void input(int vecusu[], int nivel) {
        limpiar();
        printf("Ingresa la secuencia, en orden:\n");
        for (int i= 0; i<nivel; i++) {
            scanf("%d", &vecusu[i]);
            limpiarbuffer();
        }

    }

    bool comparar(int vecsec[], int vecusu[], int nivel, bool continuar) {
        for (int i = 0; i < nivel; i++) {
            if (vecsec[i] != vecusu[i]) {
                continuar = false;
            }
        }
        return continuar;

    }

    // * Funciones sobre la UI del juego:
    void limpiarui() {
        printf("\n>> Presione 'Enter' para volver al menú: " );
        limpiarbuffer();
        getchar();
        limpiar();
    }

    void limpiarbuffer(){
    int c;
    while((c = getchar()) != '\n' && c != EOF);  
    }

    void menu1(int stars){
    char menu[LIN][COL];

        for(int i=0; i<LIN; i++){
            for(int j=0; j<COL; j++){
                menu[i][j] = ' ';
            }
        }

        for(int i=0; i<LIN; i++){
            menu[i][0] = '|';
            menu[i][COL-1] = '|';
            for(int j=0; j<COL; j++){
            menu[0][j] = '=';
            menu[LIN-1][j] = '=';
            }
        }
        
        char titulo[]={"----> CHIMON DICHE <----"};
        char opc1[]={"> Presiona [1] para JUGAR una RONDA"};
        char opc2[]={"> Presiona [2] para VER tu NIVEL ACTUAL"};
        char opc3[]={"> Presiona [3] para SALIR"};
        int len = strlen(titulo);
        int len1 = strlen(opc1);
        int len2 = strlen(opc2);
        int len3 = strlen(opc3);

        for (int j = 1; j<=stars && j <COL-1; j++) {
            menu [1][j] = '*';
        }

        for(int j=0; j<len && j+2 < COL-1; j++){
            menu[2][j+9] = titulo[j];
        }

        for(int j=0; j<len1 && j+2 < COL-1; j++){
            menu[4][j+2] = opc1[j];
        }

        for(int j=0; j<len2 && j+2 < COL-1; j++){
            menu[6][j+2] = opc2[j];
        }

        for(int j=0; j<len3 && j+2 < COL-1; j++){
            menu[8][j+2] = opc3[j];
        }

        for(int i=0; i<LIN; i++){
            for(int j=0; j<COL; j++){
                printf("%c",menu[i][j]);
            }
            printf("\n");
        }
    }

    int estrellas(int nivel, int stars, int record) {
        if ((nivel % 10 == 0) && (nivel > record)) {
            stars += 1;
        }
        return stars;
    }
    // * Comentarios: 

    //  Yo lo hice es funcional y avanza niveles, prácticamente está acabado.
    // Aún le faltan cosas pero cualquier movimiento importante consultarmelo por Whats o en persona, me ayudarían mucho si pudieran sacar bugs o casos límite. Traten de entenderlo.
    // Para un funcionamiento óptimo, ejecuten en consola (de su compu, no con shell)
    // Atte: Jassiel

    /*¿Cómo leer la versión? [0.0.1] <-- Versión número estandar
    [N29] <-- N simboliza el mes, 29 el día del mes.
    ¿Cómo escribirlas? Sería algo como: [0.0.X.MD] <-- X: es el número de la versión en desarrollo.
    M: es la inicial del mes en el que se elaboro.
    D: es el día de ese mes.
    Atte: Juan*/
