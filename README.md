# TIPE_thermal_exanger
Projet TIPE sur l'optimisation des performances des échangeurs thermiques : modélisation CAO (Solidworks) et impression 3D monobloc (PETG) de géométries gyroïdes (TPMS). Étude comparative face à un modèle tubulaire classique via un banc d'essai expérimental instrumenté (Arduino).

<img width="1432" height="1077" alt="image" src="https://github.com/user-attachments/assets/4becaf17-479b-4143-a8b9-efbd74b56b0b" />

Un échangeur thermique est un dispositif qui permet de transférer de l’énergie sous forme de chaleurs d’un fluide vers un autre sans les mélangé. Aujourd’hui ils sont partout dans l’industrie. Et il on une forme simple ou un faisceau de tuyau contenant un premier fluide passe dans une calndre remplie du deuxième flude.

<img width="1437" height="1077" alt="image" src="https://github.com/user-attachments/assets/0d197452-394a-4411-ab18-d179cf562871" />

Cependant depuis quelques année on voit l’émergences de la fabrication additives. Ce nouveau procédé industriel permet la fabrication de nouvelles formes beaucoup plus complexes (comme on peut le voir ici ). Qui plus est, au 20 ème siècle les mathématiciens on chercher maximiser la surface séparant 2 volumes identiques. Tout en faisant en sortes que cette surface soit périodique dans les 3 dimensions. C’est ainsi qu’est né la famille des TPMS. En effet maximiser la surface influe directement sur le transfert thermique. Et un critère essentiel lorsque l’on achète un échangeur est son encombrement.

C’est ainsi qu’avec mon camarade nous avons choisi d’étudier deux TPMS, la Schawrtz primitive et la gyroïdes pour déterminer quel est le gain de ces formes.

<img width="1438" height="1077" alt="image" src="https://github.com/user-attachments/assets/409e79e0-cd6f-4341-bd1f-d7c8b3fde4af" />

Je me suis occupé de modéliser les échangeurs TPMS, et d’expérimenté l’échangeur gyroide et tubulaire. Tandis que mon camarade à travaller dans un premier temps sur les échangeurs tubulaire et à expérimenté l’échangeur primitive et tubulaire chicanée. 
Je vous propose donc de revenir sur notre projet avec dans un premier notre cahier des charges qui à poser le cadre de notre conception puis sur la partie théorique qui nous a permis de déterminer les éléments à mesurer et à simuler pour comparer nos échangeurs thermique et puis enfin dans un dernier temps nous nous pencherons sur la partie expérimental. 

Ceci dans l’objectif de déterminer le gain en puissance mais aussi de caractériser nos échangeurs pour un encombrement donné !

<img width="1437" height="1078" alt="image" src="https://github.com/user-attachments/assets/1ac43ebf-b1f1-4704-8cc4-65fb668af1ea" />

Pour commencer, le cahier des charges est le suivant, 

Il faut une paroi d’une épaisseur minimal de 2 mm, sinon on obtient (pointer cette image) 
Une pièce en métal coute près de 10 000 € ainsi il faut que l’on utilise autre chose. Au lycée on a 3 matériaux : Le PLA, l’ABS et le PETG
Le PLA n’a pas passé le test de résistance à l’eau chaude, nous l’avons donc exclu
L’ ABS a passé ce test avec succés comme le PETG mais nous ne l’avons pas retenue car il a une moins bonne imprimabilité que le PETG. 
Enfin, il faut aussi que notre échangeur soit séparé en 3 parties parce qu’on veut économiser de la matière et simpliflier l’impressions


<img width="1437" height="1077" alt="image" src="https://github.com/user-attachments/assets/6ec616e5-568e-4cae-9fd3-09573836ef17" />

Il y a 3 pièces qui intègre la logique de la fabrication additive, à commencer par : 
Le socle qui viendra fermer l’échangeur et assura la mise en position des éléments. 
Le corps qui est est comparable à une calandre, c’est la coque externe qui définit l’emcombrement de notre échangeur.  
La maile que l’on vient changer pour tester notre forme intérieur. 

Ici vous avez l’assemblage complet du schwartz primitive. On a aussi décidé de faire passer le fluide chaud à l’intérieur dans le but de limiter les pertes thermiques vers l’extérieur. 


<img width="1437" height="1077" alt="image" src="https://github.com/user-attachments/assets/eea68932-46a6-442b-8c69-376288c35b65" />
Revenons un peu plus en détaille sur la création de la maille avec l’échangeur gyroïde

C’est de loin le plus dur à modéliser. Il a fallu dessiner une maille elémentaire en surfacique sur solidworks. Et comme un cristal, on l’a répété dans l’espace. Les dimensions de cette mailles sont de 20 mm de coté. il y a 6x3x3 mailles. Une fois que la maille est modéliser il faut boucher certaines entrées pour que les deux fluides ne se mélanges aux travers de la chambre de diffusion. 

Ce qui nous donne l’écoulement suivant, les deux fluides s’entre lassent en passant parfois au dessus par fois en dessous et parfois à gauche et parfois à droite. 

<img width="1436" height="1077" alt="image" src="https://github.com/user-attachments/assets/d728b3a1-c310-4cc0-ae35-a58d7477582e" />

Maintenant que nous avons dessiner nos échangeurs, il faut pouvoir les comparer et pour cela nous allons calculer leurs puissance. Dans un premier temps

D’après le premier principe industriel de la thermodynamique on a ça l’expression ci- dessus :
Mais il est nécessaire de faire quelque hypothèse 
Le régime d’écoulment est stationnaire 
Le coefficient d’échange que l’on calculera par la suite est constant 
Lorsque l’on mesure la température elle est uniforme 

Cependant la puissance est révélatrice de l’échangeur mais pas focément du motif étudié

<img width="1438" height="1078" alt="image" src="https://github.com/user-attachments/assets/d9911e60-4e20-4a85-b537-7cec9e0d6af0" />

Pour travailler sur le coté 

<img width="1440" height="1077" alt="image" src="https://github.com/user-attachments/assets/f7411246-9549-432e-b20b-cf1d92b0fa22" />

<img width="1437" height="1075" alt="image" src="https://github.com/user-attachments/assets/a20450cf-ab98-49e3-9d62-126490920e39" />

<img width="1435" height="1073" alt="image" src="https://github.com/user-attachments/assets/56164948-c5f7-4ad9-8004-5cf9bf59546f" />

<img width="1437" height="1075" alt="image" src="https://github.com/user-attachments/assets/60d74ec7-6eb1-46ed-808f-611b63cdc244" />

<img width="1437" height="1076" alt="image" src="https://github.com/user-attachments/assets/635c047a-be61-4d46-b6b8-102af3b44bde" />

<img width="1437" height="1077" alt="image" src="https://github.com/user-attachments/assets/4921c698-e411-4100-bc8f-7e8346a49925" />

<img width="1435" height="1073" alt="image" src="https://github.com/user-attachments/assets/15a7ed3c-225d-4bc4-a337-02e13737d220" />

<img width="1438" height="1077" alt="image" src="https://github.com/user-attachments/assets/4e3e22e5-fcd7-48e5-99e3-6264ab6574a9" />

<img width="1436" height="1077" alt="image" src="https://github.com/user-attachments/assets/5ec02e04-1b99-4ff3-bb81-796f07349b65" />

S<img width="1436" height="1078" alt="image" src="https://github.com/user-attachments/assets/de05fa8d-8b88-4eaf-80b3-55851949b1ce" />

<img width="1438" height="1077" alt="image" src="https://github.com/user-attachments/assets/b54ba42c-4d7c-4b27-903d-d2ab75b892eb" />

<img width="1438" height="1072" alt="image" src="https://github.com/user-attachments/assets/e036d61e-2cbd-4fb5-af7a-169eac063c75" />

<img width="1438" height="1078" alt="image" src="https://github.com/user-attachments/assets/dc709b2c-00ae-48e0-8fb6-e760bcac87be" />

<img width="1437" height="1075" alt="image" src="https://github.com/user-attachments/assets/62ebdac1-9f36-40f8-a0e7-88b66e2f5d30" />



