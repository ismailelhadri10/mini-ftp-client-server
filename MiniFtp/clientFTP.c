#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// send peut envoyer une partie seulement : on repete
void envoyerTout(int sock, char *data, int taille) {
    while (taille > 0) {
        int n = send(sock, data, taille, 0);
        if (n <= 0)
            return;
        data += n;
        taille -= n;
    }
}

int main() {
    int client;
    struct sockaddr_in serveur;
    char choix[10];

    client = socket(AF_INET, SOCK_STREAM, 0);

    serveur.sin_family = AF_INET;
    serveur.sin_port = htons(5000);
    serveur.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client, (struct sockaddr *)&serveur, sizeof(serveur)) < 0) {
        perror("Erreur de connexion");
        return 1;
    }
    printf("Connecte au serveur FTP !\n");

    do {
        printf("\n===== MENU FTP =====\n");
        printf("1. Lister le contenu du repertoire\n");
        printf("2. Envoyer un fichier\n");
        printf("3. Telecharger un fichier\n");
        printf("4. Quitter\n");
        printf("Votre choix : ");

        if (fgets(choix, sizeof(choix), stdin) == NULL)
            break;

        if (choix[0] == '1') {
            char liste[4096];
            send(client, choix, 1, 0);
            recv(client, liste, sizeof(liste), MSG_WAITALL);
            printf("\n%s", liste);
        }
        else if (choix[0] == '2') {
            char nom[256] = "", buffer[1024], reponse[32];

            printf("Nom du fichier : ");
            scanf("%255s", nom);
            getchar(); // enlever le '\n'

            FILE *f = fopen(nom, "rb");
            if (f == NULL) {
                printf("Fichier introuvable\n");
                continue;
            }

            // calculer la taille du fichier
            fseek(f, 0, SEEK_END);
            long taille = ftell(f);
            rewind(f);

            // envoyer : choix, nom, taille, contenu
            send(client, "2", 1, 0);
            envoyerTout(client, nom, sizeof(nom));
            envoyerTout(client, (char *)&taille, sizeof(taille));

            int n;
            while ((n = fread(buffer, 1, sizeof(buffer), f)) > 0)
                envoyerTout(client, buffer, n);
            fclose(f);

            recv(client, reponse, sizeof(reponse), MSG_WAITALL);
            printf("%s\n", reponse);
        }
        else if (choix[0] == '3') {
            char nom[256] = "", buffer[1024];
            long taille;

            printf("Nom du fichier : ");
            scanf("%255s", nom);
            getchar();

            // envoyer : choix, nom
            send(client, "3", 1, 0);
            envoyerTout(client, nom, sizeof(nom));

            // recevoir : taille, contenu
            recv(client, &taille, sizeof(taille), MSG_WAITALL);
            if (taille < 0) {
                printf("Fichier introuvable sur le serveur\n");
                continue;
            }

            FILE *f = fopen(nom, "wb");
            while (taille > 0) {
                int max = taille < 1024 ? taille : 1024;
                int n = recv(client, buffer, max, 0);
                if (n <= 0)
                    break;
                if (f != NULL)
                    fwrite(buffer, 1, n, f);
                taille -= n;
            }

            if (f != NULL) {
                fclose(f);
                if (taille == 0)
                    printf("Fichier telecharge\n");
            } else {
                printf("Erreur d'ecriture\n");
            }
        }
    } while (choix[0] != '4');

    send(client, "4", 1, 0);
    close(client);
    printf("Connexion fermee.\n");
    return 0;
}