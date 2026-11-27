#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// declaration tache-noeud-list
typedef struct {
    char code[20];
    int type;
    int duree;
    int nb_op;
    int operateurs[10];
} Tache;

typedef struct noeud {
    Tache t;
    struct noeud* suiv;
} Noeud;

typedef Noeud* Liste;

// creation d'une Noeud
Noeud* creation_Noeud(Tache T){
    Noeud* n;
    n = (Noeud*)malloc(sizeof(Noeud));

    if(!n)
        printf("plus d'espace\n");
    else{
        n->t = T;
        n->suiv = NULL;
    }

    return n;
}

// Saisir une Tache
void Saisir_Tache(Tache *T){

    printf("Code: ");
    scanf("%s", T->code);

    do{
        printf("Type (1-5): ");
        scanf("%d", &T->type);
    }while(T->type < 1 || T->type > 5);

    do{
        printf("Duree: ");
        scanf("%d", &T->duree);
    }while(T->duree <= 0);

    do{
        printf("Nombre d'operateurs (max 10): ");
        scanf("%d", &T->nb_op);
    }while(T->nb_op < 0 || T->nb_op > 10);

    for(int i = 0; i < T->nb_op; i++){
        printf("ID Operateur %d: ", i+1);
        scanf("%d", &T->operateurs[i]);
    }
}

// ajouter une tâche à la fin de la liste des tâches
Liste Ajouter_Tache(Liste L, Tache T){

    Noeud* n = creation_Noeud(T);

    if(L == NULL)
        return n;

    Noeud* p = L;
    while(p->suiv != NULL)
        p = p->suiv;

    p->suiv = n;
    return L;
}

// afficher la liste des tâches
void Afficher_Liste(Liste L){

    Noeud* p = L;
    while(p != NULL){

        printf("\n Code: %s", p->t.code);
        printf("\n Type: %d", p->t.type);
        printf("\n Duree: %d", p->t.duree);
        printf("\n %d Operateurs", p->t.nb_op);
        printf("\n Operateurs: ");
        for(int i = 0; i < p->t.nb_op; i++)
            printf("ID operateur %d = %d ", i+1, p->t.operateurs[i]);

        printf("\n------------------\n");
        p = p->suiv;
    }
}

// calculer la durée totale des tâches de la journée
int Duree_Tot(Liste L){

    int s = 0;
    Noeud* p = L;

    while(p != NULL){
        s = s + p->t.duree;
        p = p->suiv;
    }

    return s;
}

// retour de l’adresse de la première tâche d’une séquence (type) donnée
Noeud* Recherche(Noeud* p, int type){

    if(p == NULL)
        return NULL;

    else if(p->t.type == type)
        return p;

    else
        return Recherche(p->suiv, type);
}

// Insertion d’une tâche
Liste Inserer_Tache(Liste L, Tache T){

    Noeud* n = creation_Noeud(T);

    // liste vide
    if(L == NULL)
        return n;

    // Recherche type de tache donné
    Noeud* pos = Recherche(L, T.type);

    // type existe
    if(pos != NULL){

        // au début
        if(L == pos){
            n->suiv = L;
            return n;
        }

        // cas général (au milieu)
        Noeud* p = L;
        while(p->suiv != pos)
            p = p->suiv;

        n->suiv = pos;
        p->suiv = n;

        return L;
    }

    // type n'existe pas -> insertion à la fin
    Noeud* p = L;
    while(p->suiv != NULL)
        p = p->suiv;

    p->suiv = n;

    return L;
}

// Ajout d’un opérateur à une tâche
void Ajouter_Op(Liste L, char code[], int id){

    Noeud* p = L;

    // chercher la tâche
    while(p != NULL && strcmp(p->t.code, code) != 0)
        p = p->suiv;

    if(p == NULL){
        printf("Tache non trouvee\n");
        return;
    }

    // vérifier existence opérateur
    for(int i = 0; i < p->t.nb_op; i++){
        if(p->t.operateurs[i] == id){
            printf("Operateur deja existe\n");
            return;
        }
    }

    // max 10
    if(p->t.nb_op >= 10){
        printf("Max operateurs atteint\n");
        return;
    }

    p->t.operateurs[p->t.nb_op] = id;
    p->t.nb_op++;

    printf("Operateur ajoute avec succes\n");
}

// Suppression des tâches d’un type donné
Liste Supprimer_Taches_Type(Liste L, int type){

    // début liste
    while(L != NULL && L->t.type == type){
        Noeud* n = L;
        L = L->suiv;
        free(n);
    }

    if(L == NULL)
        return NULL;

    Noeud* p = L;

    while(p->suiv != NULL){

        if(p->suiv->t.type == type){
            Noeud* n = p->suiv;
            p->suiv = n->suiv;
            free(n);
        }
        else{
            p = p->suiv;
        }
    }

    return L;
}

// Remplacement d’un opérateur
void Remplacer_Operateur(Liste L, int ancien_id, int nouveau_id){

    Noeud* p = L;

    while(p != NULL){

        for(int i = 0; i < p->t.nb_op; i++){
            if(p->t.operateurs[i] == ancien_id)
                p->t.operateurs[i] = nouveau_id;
        }

        p = p->suiv;
    }

    printf("Remplacement termine\n");
}

// Tri de la liste (duree décroissante)
Liste Trier_Liste_Duree(Liste L){

    for(Noeud* i = L; i != NULL; i = i->suiv){
        for(Noeud* j = i->suiv; j != NULL; j = j->suiv){

            if(i->t.duree < j->t.duree){

                Tache tmp = i->t;
                i->t = j->t;
                j->t = tmp;
            }
        }
    }

    return L;
}

// calculer la durée par opérateur
int Calculer_Duree_Op(Liste L, int id){

    int s = 0;
    Noeud* p = L;

    while(p != NULL){

        for(int i = 0; i < p->t.nb_op; i++){
            if(p->t.operateurs[i] == id)
                s += p->t.duree;
        }

        p = p->suiv;
    }

    return s;
}

// vérifier séquence
int Verifier_Sequence(Liste L, int id, int Seq[], int n){

    Noeud* p = L;
    int i = 0;

    while(p != NULL && i < n){

        for(int j = 0; j < p->t.nb_op; j++){

            if(p->t.operateurs[j] == id && p->t.type == Seq[i]){
                i++;
                break;
            }
        }

        p = p->suiv;
    }

    return (i == n);
}

// efficacité opérateur
int Verifier_Efficace(Liste L, int id, int Seq[], int n, float P){

    int dop = Calculer_Duree_Op(L, id);
    int tot = Duree_Tot(L);

    if(tot == 0)
        return 0;

    float pr = ((float)dop / tot) * 100;

    if(pr < P)
        return 0;

    if(Verifier_Sequence(L, id, Seq, n) == 0)
        return 0;

    return 1;
}

//Fonction Principal (menu)

int main(){

    Liste L = NULL;
    Tache T;
    int choix;

    do{
        printf("\n===== MENU =====\n");
        printf("1. Ajouter Tache\n");
        printf("2. Afficher Liste\n");
        printf("3. Duree Totale\n");
        printf("4. Inserer Tache\n");
        printf("5. Ajouter Operateur\n");
        printf("6. Supprimer Taches par Type\n");
        printf("7. Remplacer Operateur\n");
        printf("8. Trier Liste\n");
        printf("9. Verifier Efficacite\n");
        printf("0. Quitter\n");

        printf("Choix: ");
        scanf("%d", &choix);

        switch(choix){

        case 1:
            Saisir_Tache(&T);
            L = Ajouter_Tache(L, T);
            break;

        case 2:
            Afficher_Liste(L);
            break;

        case 3:
            printf("Duree Totale = %d\n", Duree_Tot(L));
            break;

        case 4:
            Saisir_Tache(&T);
            L = Inserer_Tache(L, T);
            break;

        case 5:{
            char code[20];
            int id;

            printf("Code tache: ");
            scanf("%s", code);

            printf("ID operateur: ");
            scanf("%d", &id);

            Ajouter_Op(L, code, id);
            break;
        }

        case 6:{
            int type;

            printf("Type a supprimer: ");
            scanf("%d", &type);

            L = Supprimer_Taches_Type(L, type);
            break;
        }

        case 7:{
            int a, n;

            printf("Ancien ID: ");
            scanf("%d", &a);

            printf("Nouveau ID: ");
            scanf("%d", &n);

            Remplacer_Operateur(L, a, n);
            break;
        }

        case 8:
            L = Trier_Liste_Duree(L);
            break;

        case 9:{
            int id, n;
            float P;

            printf("ID operateur: ");
            scanf("%d", &id);

            printf("Taille sequence: ");
            scanf("%d", &n);

            int Seq[n];

            for(int i = 0; i < n; i++){
                printf("Seq[%d]: ", i);
                scanf("%d", &Seq[i]);
            }

            printf("Pourcentage P: ");
            scanf("%f", &P);

            if(Verifier_Efficace(L, id, Seq, n, P))
                printf("Operateur EFFICACE\n");
            else
                printf("NON EFFICACE\n");

            break;
        }

        }

    }while(choix != 0);

    return 0;
}
