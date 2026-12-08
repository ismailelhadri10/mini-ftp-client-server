#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <dirent.h>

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
    int serveur, client;
    struct sockaddr_in adresse;
    char choix;

    serveur = socket(AF_INET, SOCK_STREAM, 0);

    adresse.sin_family = AF_INET;
    adresse.sin_port = htons(5000);
    adresse.sin_addr.s_addr = INADDR_ANY;

    if (bind(serveur, (struct sockaddr *)&adresse, sizeof(adresse)) < 0) {
        perror("Erreur bind");
        return 1;
    }
    listen(serveur, 5);
    printf("Serveur en attente...\n");

    client = accept(serveur, NULL, NULL);
    printf("Client connecte !\n");

    // recevoir le choix (1 caractere)
    while (recv(client, &choix, 1, 0) > 0 && choix != '4') {

        // CHOIX 1 : Lister les fichiers
        if (choix == '1') {
            char liste[4096] = "";
            struct dirent *ent;
            DIR *dir = opendir("fichiers_serveur");

            if (dir != NULL) {
                while ((ent = readdir(dir)) != NULL) {
                    if (ent->d_name[0] != '.' &&
                        strlen(liste) + strlen(ent->d_name) + 2 <= sizeof(liste)) {
                        strcat(liste, ent->d_name);
                        strcat(liste, "\n");
                    }
                }
                closedir(dir);
            }
            // toujours 4096 octets
            send(client, liste, sizeof(liste), 0);
        }

        // CHOIX 2 : Recevoir un fichier
        else if (choix == '2') {
            char nom[256], chemin[300], buffer[1024];
            long taille;

            // MSG_WAITALL : attendre tous les octets demandes
            recv(client, nom, sizeof(nom), MSG_WAITALL);
            recv(client, &taille, sizeof(taille), MSG_WAITALL);

            snprintf(chemin, sizeof(chemin), "fichiers_serveur/%s", nom);
            FILE *f = fopen(chemin, "wb");

            while (taille > 0) {
                int max = taille < 1024 ? taille : 1024;
                int n = recv(client, buffer, max, 0);
                if (n <= 0)
                    break;
                if (f != NULL)
                    fwrite(buffer, 1, n, f);
                taille -= n;
            }

            char reponse[32] = "Erreur";
            if (f != NULL) {
                fclose(f);
                if (taille == 0)
                    strcpy(reponse, "Fichier recu");
            }
            send(client, reponse, sizeof(reponse), 0);
        }

        // CHOIX 3 : Envoyer un fichier au client
        else if (choix == '3') {
            char nom[256], chemin[300], buffer[1024];
            long taille = -1; // -1 = fichier introuvable

            recv(client, nom, sizeof(nom), MSG_WAITALL);
            snprintf(chemin, sizeof(chemin), "fichiers_serveur/%s", nom);
            FILE *f = fopen(chemin, "rb");

            if (f != NULL) {
                fseek(f, 0, SEEK_END);
                taille = ftell(f);
                rewind(f);
            }
            envoyerTout(client, (char *)&taille, sizeof(taille));

            if (f != NULL) {
                int n;
                while ((n = fread(buffer, 1, sizeof(buffer), f)) > 0)
                    envoyerTout(client, buffer, n);
                fclose(f);
            }
        }
    }

    printf("Client deconnecte.\n");
    close(client);
    close(serveur);
    return 0;
}