# Programmation système ENSEA in the shell : comptes rendus de TP


## Sommaire
- [ TP1 - Réalisation d un shell](#tp1--Réalisation-d-un-shell)
- [ TP2- To be continued](#tP2--to-be-continued)
---
### Objectifs 

- Réaliser un micro shell enseah, affichant les codes de sortie et les temps d’exécution
des programmes lancés. 
- Le shell est un programme qui attend que l'utilisateur tape une commande, l'exécute, puis attend la suivante.


## TP1 - Réalisation d'un shell

Fonctions utilisées : 
- `strnlen` calcule la longueur sans dépasser la limite donnée.
- `write (int fd , void * buf , size_t count)` écrit jusqu'à count octets dans le fichier associé au descripteur fd depuis le tampon pointé par buf.
- `read (int fd , void * buf , size_t count)` lit jusqu'à count octets depuis le descripteur de fichier fd dans le tampon pointé par buf 
- `fork()` crée une copie du processus parent 
- `execl(const char *path, const char *arg, NUll) ` remplace le programme en cours par un autre. Si execlp réussit, les lignes suivantes ne sont jamais exécutées. Les paramètres sont : l'indication de l'exécutable à lancer, les parametres à transmettre au main() de l'exécutable, le pointeur NULL pour marquer la fin. 


# Affichage de bienvenu 

On se contente dans un premier temps d'afficher les messages de bienvenue parcequ'on est poli dans notre shell : 
```c
static void display_welcome(void) {
    size_t len = strnlen(WELCOME_MSG, sizeof(WELCOME_MSG));
    (void)write(STDOUT_FILENO, WELCOME_MSG, len);
}
```
Extrait du code1 ( TP1/src/ code1.c )

Les affichages sont réalisés avec l'appel système write, qui écrit directement à l'écran.
La saisie est lue avec l'appel système read dans la fonction display_prompt() . 


# Gestion d'une commande de l'utilisateur 
On souhaite ensuite que le shell soit capable de lire une commande de l'utilisateur,  l'executer  et attendre une eventuelle autre commande. Soucis : on ne peut aps se contenter de l'utilisation d'un simple read() car la touche Entrée ajoute un retour à la ligne à la fin du texte. Solution : on réalise la fonction read_command() code2 ( TP1/src/code2.c). Le programme supprime le retour à la ligne et termine la chaîne par le caractère \0. Sans cette étape, le nom de la commande serait incorrect.


On crée ensuite un processus enfant à l'aide de fork() dans le main qui éxecute la commande de l'utilisateur va execlp qui remplace le processus parent par l'enfant, le parent ( shell) est mis en attente : 

```c
  pid_t pid = fork();

    /* error process , the fork didnt worked */
    if (pid < 0) {
        perror("fork");
        return;
    }
    /* cas du controle D */
    if (pid == 0) {

        /* Child process: replace with the requested command */
        execlp(cmd, cmd, NULL);
        perror("exec");
        _exit(EXIT_FAILURE);
    }
```
Extrait de ( TP1/src/code2.c fonction execute_simple_command )


On souhaite afficher ( par exemple) la date , cela se fait via l'utilisation du fils qui possède déjà la commande date lorsqu'on appelle le fils ( cf code ci-dessus) . 

# Exit 
On souhaite ensuite pouvoir quitter le shell avec un ctrl^D  et afficher un petit message (car on est poli)  :

```c
if (bytes_read == 0) {
            write(STDOUT_FILENO, BYE_MSG, strnlen(BYE_MSG, sizeof (BYE_MSG)));
            break;
        }

        if (strnlen(cmd, sizeof(cmd)) > 0) {
            if (strncmp(cmd, EXIT_MSG, sizeof(cmd)) == 0){
            write(STDOUT_FILENO, BYE_MSG, strnlen(BYE_MSG, sizeof (BYE_MSG)));
            break;
        }
            execute_simple_command(cmd);
        }
```
Extrait du code3.c (tp1/src/code3.c)
Lorsqu'on fait ctrlD , le buffer est vide. Dans ce cas là, si le buffer est nul,  on affiche BYE_MSG sur la console puis on quitte le shell. 

## Conclusion 
- Nous avons réalisé la première partie du shell : affichage de message de bienvenue,  capable de lire et executer la commande d'un utilistaeur via l'utilisation d'un proecss fils.
- Gestion du exit via ctrl D et affichage d'un message
- Les commandes valides sont : ls , date, exit

Point d'amélioration : permettre l'affichage de fortune ( utilisation d'une autre librairie) 

