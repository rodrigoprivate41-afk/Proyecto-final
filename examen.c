#include <stdio.h>
#define Maximosoyentes 100
#define Canciones 10

int votos_oyentes[Maximosoyentes][3];  
int puntos_cancion[Canciones];       
int puntos_oyentes[Maximosoyentes]; 
int total_oyentes = 0;

void leerVotos()
{
    int c1, c2, c3;
    int i = 0;

    printf("=== Lectura de votos ===\n");

    while (i < Maximosoyentes)
      {
        printf("Oyente %d - ingresa 3 numeros de canciones: ", i);
        scanf("%d %d %d", &c1, &c2, &c3);

        if (c1 == -1) 
        {
            break;
        }

        votos_oyentes[i][0] = c1;
        votos_oyentes[i][1] = c2;
        votos_oyentes[i][2] = c3;

        i++;
    }

    total_oyentes = i;
}

void calcularVotosCanciones() 
{
    int i;

    
    for (i = 0; i < Canciones; i++)
      {
        puntos_cancion[i] = 0;
      }

   
    for (i = 0; i < total_oyentes; i++)
      {
        int c1 = votos_oyentes[i][0];
        int c2 = votos_oyentes[i][1];
        int c3 = votos_oyentes[i][2];

        puntos_cancion[c1] += 3;
        puntos_cancion[c2] += 2;
        puntos_cancion[c3] += 1;
    }

    printf("\n=== Puntos por cancion ===\n");
  
    for (i = 0; i < Canciones; i++) 
    {
        printf("Cancion %d: %d puntos\n", i, puntos_cancion[i]);
    }
}

void encontrarPrimerasDos(int *primera, int *segunda)
{
    int i;
    int max1 = -1, max2 = -1;

    *primera = -1;
    *segunda = -1;

    for (i = 0; i < Canciones; i++) 
    {
        if (puntos_cancion[i] > max1)
        {
            max2 = max1;
            *segunda = *primera;

            max1 = puntos_cancion[i];
            *primera = i;
        } else if (puntos_cancion[i] > max2)
        {
            max2 = puntos_cancion[i];
            *segunda = i;
        }
    }

    printf("\n1a cancion mas votada: %d\n", *primera);
    printf("2a cancion mas votada: %d\n", *segunda);
}

void calcularPuntosOyentes(int primera, int segunda)
{
    int i;
    for (i = 0; i < total_oyentes; i++) 
    {
        puntos_oyentes[i] = 0;
    }
    for (i = 0; i < total_oyentes; i++)
      {
        int c1 = votos_oyentes[i][0];
        int c2 = votos_oyentes[i][1];
        int c3 = votos_oyentes[i][2];

        int acierto1 = 0;
        int acierto2 = 0;

        if (c1 == primera || c2 == primera || c3 == primera)
        {
            puntos_oyentes[i] += 30;
            acierto1 = 1;
        }

        if (c1 == segunda || c2 == segunda || c3 == segunda)
        {
            puntos_oyentes[i] += 20;
            acierto2 = 1;
        }

        if (acierto1 == 1 && acierto2 == 1)
        {
            puntos_oyentes[i] += 10;
        }
    }
    printf("\n=== Puntos finales de los oyentes ===\n");
  
    for (i = 0; i < total_oyentes; i++) 
    {
        printf("Oyente %d: %d puntos\n", i, puntos_oyentes[i]);
    }
}

void encontraralGanador() 
{
    int i;
    int max = -1;
    int ganador = -1;

    for (i = 0; i < total_oyentes; i++) 
    {
        if (puntos_oyentes[i] > max) 
        {
            max = puntos_oyentes[i];
            ganador = i;
        }
    }

    printf("\n=== Ganador del concurso ===\n");
    printf("El oyente ganador es el numero %d con %d puntos.\n", ganador, max);
}

int main() 
{
    int primera, segunda;
    leerVotos();
    calcularVotosCanciones();
    encontrarPrimerasDos(&primera, &segunda);
    calcularPuntosOyentes(primera, segunda);
    encontraralGanador();

    return 0;
}
