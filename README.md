# Projet_Crash_Tech

Etapes de compilation :

- Ouvrir un terminal en faisant Alt+F2 et en tapant "gnome-terminal"
- Copier l'adresse URL du lien github du projet Projet_Crash_Tech
- Dans le terminal, taper "git clone " puis coller l'adresse url et appuyer sur entrée (cela permet de créer un dossier Projet_Crash_Tech où les fichiers du github sont clonés)
- Taper "cd Projet_Crash_Tech" puis appuyer sur entrée pour être dans le dossier du projet
- Taper "make" puis appuyer sur entrée pour créer l'exécutable crashTech
- Mettre le fichier de données (CSV) dans le dossier Projet_Crash_Tech
- Taper "./crashTech " puis selon le mode souhaité :
  - Pour les statistiques par année, taper "YEAR_DATA " puis le nom du fichier de données et appuyer sur entrée
  - Pour la pyramide des âges, taper "AGE_DATA " puis le nom du fichier de données et appuyer sur entrée
  - Pour le détail d'un accident, taper "CRASH_DATA " puis le nom du fichier de données et appuyer sur entrée
- Après fin d'utilisation du projet, taper "make clean" si une suppression de l'exécutable est souhaitée
