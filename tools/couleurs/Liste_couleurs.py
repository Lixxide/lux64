import pygame
pygame.init()
screen = pygame.display.set_mode((1300, 680))
palette=pygame.image.load("palette.webp").convert_alpha()
img=input("img : ")
v=input("var : ")
image_a_decoder_zebi_j_ai_pas_d_inspi_pour_le_nom_de_cette_variable_debrouille_toi_frere=pygame.image.load(img).convert_alpha()
nmbr_de_pixel_largeur=image_a_decoder_zebi_j_ai_pas_d_inspi_pour_le_nom_de_cette_variable_debrouille_toi_frere.get_width()
nmbr_de_pixel_hauteur=image_a_decoder_zebi_j_ai_pas_d_inspi_pour_le_nom_de_cette_variable_debrouille_toi_frere.get_height()
liste_finale=[]
for i in range(nmbr_de_pixel_hauteur):
    for k in range(nmbr_de_pixel_largeur):
        for j in range(512):
            if image_a_decoder_zebi_j_ai_pas_d_inspi_pour_le_nom_de_cette_variable_debrouille_toi_frere.get_at((k,i))==palette.get_at((j,0)):
                liste_finale.append(str(j//2))
                break
print("static const uint8_t "+v+"[] = {\n"+(",".join(liste_finale))+"\n};")