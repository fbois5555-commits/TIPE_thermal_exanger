# TIPE_thermal_exanger
Projet TIPE sur l'optimisation des performances des échangeurs thermiques : modélisation CAO (Solidworks) et impression 3D monobloc (PETG) de géométries gyroïdes (TPMS). Étude comparative face à un modèle tubulaire classique via un banc d'essai expérimental instrumenté (Arduino).

<img width="1432" height="1077" alt="image" src="https://github.com/user-attachments/assets/4becaf17-479b-4143-a8b9-efbd74b56b0b" />

Un échangeur thermique est un dispositif qui permet de transférer de l’énergie sous forme de chaleur d’un fluide vers un autre sans les mélanger. Aujourd’hui, ils sont partout dans l’industrie. Ils ont généralement une forme simple où un faisceau de tuyaux contenant un premier fluide passe dans une calandre remplie du deuxième fluide.

<img width="1437" height="1077" alt="image" src="https://github.com/user-attachments/assets/0d197452-394a-4411-ab18-d179cf562871" />

Cependant, depuis quelques années, on voit l’émergence de la fabrication additive. Ce nouveau procédé industriel permet la fabrication de formes beaucoup plus complexes (comme on peut le voir ici). Qui plus est, au XXe siècle, les mathématiciens ont cherché à maximiser la surface séparant deux volumes identiques, tout en faisant en sorte que cette surface soit périodique dans les trois dimensions. C’est ainsi qu’est née la famille des TPMS (Triply Periodic Minimal Surfaces). En effet, maximiser la surface influe directement sur le transfert thermique. De plus, un critère essentiel lorsque l’on achète un échangeur est son encombrement.

C’est ainsi qu’avec mon camarade, nous avons choisi d’étudier deux TPMS, la Schwartz primitive et la gyroïde, pour déterminer quel est le gain apporté par ces formes.

<img width="1438" height="1077" alt="image" src="https://github.com/user-attachments/assets/409e79e0-cd6f-4341-bd1f-d7c8b3fde4af" />

Je me suis occupé de modéliser les échangeurs TPMS et d’expérimenter les échangeurs gyroïde et tubulaire, tandis que mon camarade a travaillé dans un premier temps sur les échangeurs tubulaires et a expérimenté l'échangeur primitif et le tubulaire chicané.

Je vous propose donc de revenir sur notre projet avec, dans un premier temps, notre cahier des charges qui a posé le cadre de notre conception, puis la partie théorique qui nous a permis de déterminer les éléments à mesurer et à simuler pour comparer nos échangeurs thermiques. Enfin, dans un dernier temps, nous nous pencherons sur la partie expérimentale.

Ceci dans l’objectif de déterminer le gain en puissance, mais aussi de caractériser nos échangeurs pour un encombrement donné !

<img width="1437" height="1078" alt="image" src="https://github.com/user-attachments/assets/1ac43ebf-b1f1-4704-8cc4-65fb668af1ea" />

Pour commencer, le cahier des charges est le suivant :

Il faut une paroi d’une épaisseur minimale de 2 mm.
Une pièce en métal coûtant près de 10 000 €, il fallait utiliser une autre méthode. Au lycée, nous disposons de 3 matériaux : le PLA, l’ABS et le PETG.
Le PLA n’ayant pas passé le test de résistance à l’eau chaude, nous l’avons exclu.
L’ABS a passé ce test avec succès, tout comme le PETG, mais nous ne l’avons pas retenu car il présente une moins bonne imprimabilité que le PETG.
Enfin, il fallait aussi que notre échangeur soit séparé en 3 parties car nous voulions économiser de la matière et simplifier l’impression.


<img width="1437" height="1077" alt="image" src="https://github.com/user-attachments/assets/6ec616e5-568e-4cae-9fd3-09573836ef17" />

Il y a 3 pièces qui intègrent la logique de la fabrication additive, à commencer par :

- Le socle, qui viendra fermer l’échangeur et assurera la mise en position des éléments.

- Le corps, qui est comparable à une calandre ; c’est la coque externe qui définit l’encombrement de notre échangeur.

- La maille, que l’on vient changer pour tester notre forme intérieure.

Ici, vous avez l’assemblage complet de la Schwartz primitive. Nous avons aussi décidé de faire passer le fluide chaud à l’intérieur dans le but de limiter les pertes thermiques vers l’extérieur. 


<img width="1437" height="1077" alt="image" src="https://github.com/user-attachments/assets/eea68932-46a6-442b-8c69-376288c35b65" />
Revenons un peu plus en détail sur la création de la maille avec l’échangeur gyroïde.

C’est de loin le plus dur à modéliser. Il a fallu dessiner une maille élémentaire en surfacique sur Solidworks et, comme pour un cristal, nous l’avons répétée dans l’espace. Les dimensions de cette maille sont de 20 mm de côté, pour un total de 6x3x3 mailles. Une fois la maille modélisée, il a fallu boucher certaines entrées pour que les deux fluides ne se mélangent pas à travers la chambre de diffusion.

Ce qui nous donne l’écoulement suivant : les deux fluides s’entrelacent en passant parfois au-dessus, parfois en dessous, parfois à gauche et parfois à droite.

<img width="1436" height="1077" alt="image" src="https://github.com/user-attachments/assets/d728b3a1-c310-4cc0-ae35-a58d7477582e" />

Maintenant que nous avons dessiné nos échangeurs, il faut pouvoir les comparer, et pour cela nous allons calculer leur puissance dans un premier temps.

D’après le premier principe industriel de la thermodynamique, on obtient l’expression ci-dessus.
Mais il est nécessaire de faire quelques hypothèses :

- Le régime d’écoulement est stationnaire.

- Le coefficient d’échange (que l’on calculera par la suite) est constant.

- La température mesurée est uniforme.

Cependant, la puissance est révélatrice de l’échangeur dans sa globalité, mais pas forcément du motif étudié en lui-même.

<img width="1438" height="1078" alt="image" src="https://github.com/user-attachments/assets/d9911e60-4e20-4a85-b537-7cec9e0d6af0" />

Pour quantifier la performance de notre motif, on calcule U, le coefficient d’échange, qui s’obtient de 2 manières différentes.

D’après la revue "Techniques de l'Ingénieur" qui nous a été fournie par notre contact :
On obtient théoriquement U avec cette expression, et pour connaître h, on utilise cette deuxième expression qui dépend directement du nombre de Nusselt.

Pour obtenir le U expérimental, on utilise cette expression avec l’écart de température logarithmique qui se calcule ainsi (DTa étant l’écart entre les entrées et DTb l'écart entre les sorties). On en déduit qu’il faut mesurer les températures et les débits.


<img width="1440" height="1077" alt="image" src="https://github.com/user-attachments/assets/f7411246-9549-432e-b20b-cf1d92b0fa22" />

Nous avons ensuite réalisé une simulation sur les maquettes pour, dans un premier temps, nous assurer que nous allions bien observer un écart de température, mais aussi pour pouvoir comparer les modèles expérimental et simulé. Nous avons donc, à chaque fois, défini les débits d’entrée et de sortie, ainsi que les températures d’entrée des fluides.
Enfin, par manque de moyens informatiques, nous n’avons pas réussi à simuler un modèle gyroïde. Après en avoir discuté avec notre contact, cela n’aurait pas été pertinent car la complexité des formes nécessite un maillage très fin, et nous n'avions pas la capacité de réaliser la simulation avec la précision requise.

<img width="1437" height="1075" alt="image" src="https://github.com/user-attachments/assets/a20450cf-ab98-49e3-9d62-126490920e39" />

Maintenant que les modèles sont dessinés, il ne reste plus qu’à les fabriquer.

Nous avons commencé par un premier échangeur tubulaire et nous avons observé un mélange des deux fluides (en effet, les températures s’équilibraient parfaitement). Nous avons donc cherché à étanchéifier le système. Pour ce faire, nous avons identifié les parois causant les fuites et y avons appliqué une première pâte à joint, qui n'a pas fonctionné car elle bougeait lors de la mise en position. Nous avons ensuite tenté une deuxième pâte à joint, mais avec les mêmes difficultés. Enfin, nous avons essayé d’utiliser du silicone, mais encore une fois, il était trop difficile à bien l'appliquer.

Nous nous sommes alors résolus à imprimer nos échangeurs d’un seul bloc (monobloc). S'il n’y a plus de voie de passage, il n’y a plus de fuite.

<img width="1435" height="1073" alt="image" src="https://github.com/user-attachments/assets/56164948-c5f7-4ad9-8004-5cf9bf59546f" />

Mais cela n’a pas suffi. En effet, lors de la première expérimentation, nous avons observé que lorsque l’on alimentait un seul canal, de l’eau sortait par le deuxième. Nous avons donc cherché où l’eau passait, et c’est en autopsiant l’échangeur que nous avons eu notre réponse. Le slicer (logiciel de tranchage) que nous utilisions pour imprimer n’était pas le même que celui utilisé pour vérifier la modélisation. Au niveau de la jonction entre les gyroïdes et le reste de l’échangeur, il y avait des superpositions de corps volumiques qui ont été mal gérées par le logiciel de tranchage. De ce fait, nous avons eu des dizaines, voire des centaines de micro-fuites. Nous avons heureusement pu corriger facilement ce problème.


<img width="1437" height="1075" alt="image" src="https://github.com/user-attachments/assets/60d74ec7-6eb1-46ed-808f-611b63cdc244" />

Il nous restait à nous occuper des capteurs. J’ai étalonné les capteurs de température, tandis que mon camarade s’est occupé des débitmètres. Pour ce faire, nous avons décidé de les étalonner en relatif, c’est-à-dire les uns par rapport aux autres. C’est amplement suffisant ici car nous ne travaillons qu’avec des différences de température. Nous avons donc plongé les capteurs dans un volume d’eau à température homogène, puis ajusté la sonde 4.

<img width="1437" height="1076" alt="image" src="https://github.com/user-attachments/assets/635c047a-be61-4d46-b6b8-102af3b44bde" />

Enfin, tout était prêt pour l’expérimentation. Nous avons monté le banc avec l’échangeur (ici en noir), les débitmètres en entrée et les sondes de température (ici en rouge). Toutes les informations étaient ensuite gérées par la carte Arduino, générant un fichier texte contenant toutes les valeurs de température au cours du temps.

<img width="1437" height="1077" alt="image" src="https://github.com/user-attachments/assets/4921c698-e411-4100-bc8f-7e8346a49925" />

On relève la courbe suivante : nous avons alimenté le circuit d’eau chaude, puis le circuit d’eau froide. Ensuite, nous avons attendu que les températures se stabilisent et nous les avons relevées.

<img width="1435" height="1073" alt="image" src="https://github.com/user-attachments/assets/15a7ed3c-225d-4bc4-a337-02e13737d220" />

Une fois toutes les températures obtenues, il ne reste plus qu’à conclure.

- Ici, nous avons un premier graphique qui regroupe la puissance de chacun de nos échangeurs, avec en vert les résultats expérimentaux et en bleu ceux qui sont simulés.

- On remarque que la puissance de la gyroïde est 50 % supérieure à celle du modèle tubulaire, ce qui s'explique par un régime plus turbulent et par une surface d'échange 6 % plus grande. Nous n’avons pas pu imprimer de toutes petites mailles gyroïdes (ce qui aurait encore amélioré les échanges), mais l’échangeur tubulaire n’a pas non plus pu être optimisé au maximum. Le gain réel reste donc très significatif (supérieur à 30 %).

- En effet, mon camarade a aussi montré que, bien que le régime soit plus turbulent, il est essentiel de prendre en compte la surface d’échange.

- Enfin, sur le deuxième graphique, nous avons U (le coefficient d'échange) en fonction de la méthode de calcul et de l’échangeur.

- Concernant la comparaison des modèles, on remarque que le modèle expérimental est proche du modèle simulé. Cependant, il y a un écart significatif avec le modèle théorique, ce qui souligne bien la difficulté d’anticiper précisément les phénomènes thermodynamiques, notamment à cause de la complexité de l'écoulement interne.

- On remarque que la gyroïde reste nettement supérieure au modèle tubulaire. Si nous avions réussi à imprimer notre maille de Schwartz primitive en plus petit, nous aurions très probablement obtenu un gain supérieur à ce qu’il est possible d’obtenir avec un tubulaire chicané.

- Enfin, il est clair que ces formes sont plus performantes et qu’elles représentent l’avenir des échangeurs thermiques. Si elles ne sont pas encore massivement déployées aujourd'hui, c’est d’une part à cause des logiciels de CAO qui peinent à gérer des géométries générant des fichiers extrêmement lourds (de l’ordre du gigaoctet pour un litre de gyroïde avec un paramètre de maille de 1 mm). D'autre part, il y a une vraie difficulté industrielle à alimenter ces formes complexes sous des pressions de l’ordre de 200 à 300 bars.


<img width="1438" height="1077" alt="image" src="https://github.com/user-attachments/assets/4e3e22e5-fcd7-48e5-99e3-6264ab6574a9" />

<img width="1436" height="1077" alt="image" src="https://github.com/user-attachments/assets/5ec02e04-1b99-4ff3-bb81-796f07349b65" />

S<img width="1436" height="1078" alt="image" src="https://github.com/user-attachments/assets/de05fa8d-8b88-4eaf-80b3-55851949b1ce" />

<img width="1438" height="1077" alt="image" src="https://github.com/user-attachments/assets/b54ba42c-4d7c-4b27-903d-d2ab75b892eb" />

<img width="1438" height="1072" alt="image" src="https://github.com/user-attachments/assets/e036d61e-2cbd-4fb5-af7a-169eac063c75" />

<img width="1438" height="1078" alt="image" src="https://github.com/user-attachments/assets/dc709b2c-00ae-48e0-8fb6-e760bcac87be" />

<img width="1437" height="1075" alt="image" src="https://github.com/user-attachments/assets/62ebdac1-9f36-40f8-a0e7-88b66e2f5d30" />



