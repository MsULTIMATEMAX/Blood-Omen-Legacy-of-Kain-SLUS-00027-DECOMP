#ifndef CONSTANTES_H
#define CONSTANTES_H

/* Los nombres de los numeros del juego, con la prueba de donde sale cada uno. Un numero que no
 * se sabe que es sigue siendo un numero en el codigo. En que campos, variables y parametros se
 * usa cada grupo lo dice config/constantes.txt; tools/constantes.py los pone en src/ y comprueba
 * que no queda ninguno sin su nombre. Mas sobre lo que hace cada cosa: docs/JUEGO.md. */

/* Kain.forma: el arma que lleva o en que esta convertido. Entre parentesis, como se llama su
 * sprite (Sprite_LeeKain) o su icono (Sprite_CargaForma) y el sonido que hace. */
enum {
    FORMA_ESPADA,       /* REG; SWING.VAG */
    FORMA_MAZA,         /* MAC; MACE.VAG */
    FORMA_HACHA,        /* AXE */
    FORMA_ESPADA_FUEGO, /* FLM; FLAMESW.VAG */
    FORMA_ESPADA_ALMAS, /* SOL; SOUL.VAG */
    FORMA_LOBO,         /* KAINWOLF, WLF */
    FORMA_NIEBLA,       /* MIST, MST */
    FORMA_MURCIELAGO,   /* BAT */
    FORMA_DISFRAZ,      /* DISGUISE, DIS */
    FORMA_PROLOGO,      /* WKAIN: como empieza la partida (Kain_EmpiezaPrologo) */
    FORMA_POSEIDO       /* mueve a otro personaje (Kain_EntraEnObjeto) */
};

/* Kain.armadura; entre parentesis, su sprite (Sprite_LeeKain) */
enum {
    ARMADURA_HIERRO,   /* IRON2 */
    ARMADURA_HUESO,    /* BONE2 */
    ARMADURA_CAOS,     /* CHAS2 */
    ARMADURA_CARNE,    /* FLSH2 */
    ARMADURA_ESPECTRAL /* WAD2 */
};

/* Kain.estado: lo que hace (Kain_Anima) */
enum {
    KAIN_ANDA,
    KAIN_GOLPEA = 2,
    KAIN_HECHIZO,        /* usa un hechizo; con FORMA_LOBO, salta */
    KAIN_EMPUJA,         /* lleva 11 pasos contra algo que no lo deja pasar (Kain_DaPaso) */
    KAIN_QUIETO,
    KAIN_EMPUJADO,       /* por un golpe o por el suelo */
    KAIN_AGARRA,         /* para beber su sangre (Kain_Agarra) */
    KAIN_MUERE = 9,
    KAIN_MUERTO = 14,    /* ya ha caido */
    KAIN_CAMBIA,         /* desde aqui cambia de forma (Kain_CambiaForma); este no lo pone nadie */
    KAIN_A_LOBO,
    KAIN_A_NIEBLA,
    KAIN_A_MURCIELAGO,
    KAIN_A_DISFRAZ,
    KAIN_DE_LOBO,        /* desde aqui vuelve a la forma normal */
    KAIN_DE_NIEBLA,
    KAIN_DE_MURCIELAGO,
    KAIN_DE_DISFRAZ
};

/* Kain.accion: su animacion (columna de g_kain_pasos, g_kain_orden y g_kain_primero) */
enum {
    ACCION_ANDA,
    ACCION_GOLPEA,
    ACCION_HECHIZO,
    ACCION_EMPUJA,
    ACCION_QUIETO,
    ACCION_EMPUJADO,
    ACCION_AGARRA,
    ACCION_MUERE = 8
};

/* Kain.tipo_hechizo y g_hechizo_propio: que hace el hechizo elegido */
enum {
    CONJURO_LANZA,          /* un proyectil (Efecto_LanzaKain) */
    CONJURO_PROPIO,         /* actua sobre Kain (Hechizo_EmpiezaPropio) */
    CONJURO_NINGUNO = 0xFF
};

/* Los personajes se numeran desde 1 (Objeto.numero). En g_ocupacion (quien esta en cada casilla) y
 * en Efecto.lanzador y Efecto.objetivo, 0 es nadie, y ademas: */
#define NUMERO_KAIN 0xFA
#define NUMERO_DEVUELTO 0xFB /* un proyectil que ha rebotado en Kain: ya puede darle a cualquiera (Efecto_Rebota) */

/* Objeto.tipo y Efecto.tipo_lanzador: que personaje es. El numero es el de su sprite, CHARnnnn.SHA
 * (Sprite_CargaPersonaje). Solo estan los que el codigo reconoce. Los que no se sabe como se llaman
 * llevan el nombre de lo que se ve en su dibujo; la lista de los 197, en docs/JUEGO.md */
enum {
    PERSONAJE_TENTACULOS = 6,             /* torso con cuernos sobre cuatro tentaculos */
    PERSONAJE_MUJER_GRANATE = 7,          /* las dos mujeres que atacan */
    PERSONAJE_MUJER_TURQUESA = 8,
    PERSONAJE_ZOMBI = 9,
    PERSONAJE_SOMBRA = 10,                /* todo su dibujo es del color 15, el de las sombras */
    PERSONAJE_NUPRAPTOR = 17,
    PERSONAJE_PERRO_FUEGO = 21,
    PERSONAJE_ELZEVIR = 25,
    PERSONAJE_CUCHILLOS_BLANCO = 27,      /* los cuatro que lanzan cuchillos, por la ropa */
    PERSONAJE_BRUTO_ANTORCHA = 31,
    PERSONAJE_OTTMAR = 32,                /* el rey, cuando lucha: hablando es el 133 */
    PERSONAJE_DEMONIO_VERDE = 35,         /* echa gas en su segundo ataque */
    PERSONAJE_DEMONIO_GRIS = 36,          /* lanza un rayo */
    PERSONAJE_MUNECO = 39,                /* los dos que levanta Elzevir (Elzevir_LevantaMuerto) */
    PERSONAJE_MUNECO_MARRON = 40,
    PERSONAJE_BANE = 50,
    PERSONAJE_AZIMUTH = 51,
    PERSONAJE_ARIEL = 58,                 /* la unica de los Pilares (mapa 63, seccion 0) */
    PERSONAJE_LANZASANGRE = 61,
    PERSONAJE_ZOMBI_GRIS = 63,
    PERSONAJE_DEJOULE = 64,
    PERSONAJE_MALEK = 66,
    PERSONAJE_MORTANIUS = 67,
    PERSONAJE_ESPANTAPAJAROS = 72,        /* lanza sus dos cuervos */
    PERSONAJE_ESQUELETO = 73,             /* los que trae Mortanius (Mortanius_CuentaAyudantes) */
    PERSONAJE_PUAS = 77,                  /* las lanza a los ocho lados */
    PERSONAJE_WILLIAM = 78,
    PERSONAJE_MUJER_AMARILLA = 83,        /* las que no atacan */
    PERSONAJE_MUJER_AZUL = 87,
    PERSONAJE_MUJER_ROSA = 90,
    PERSONAJE_MUJER_VERDE = 92,
    PERSONAJE_MUJER_CUADROS = 95,
    PERSONAJE_PRESO = 99,                 /* de aqui a PERSONAJE_PRESO_ULTIMO, gente encadenada */
    PERSONAJE_PRESA_VERDE = 107,          /* de aqui a PERSONAJE_PRESA_AZUL3, mujeres */
    PERSONAJE_PRESA_VERDE2 = 108,
    PERSONAJE_PRESA_VERDE3 = 109,
    PERSONAJE_PRESA_AZUL = 110,
    PERSONAJE_PRESA_AZUL2 = 111,
    PERSONAJE_PRESA_AZUL3 = 112,
    PERSONAJE_PRESO_ULTIMO = 113,
    PERSONAJE_BOLA_PINCHOS = 114,
    PERSONAJE_CUCHILLOS_ROJO = 117,
    PERSONAJE_HACHA_ARRIBA = 118,         /* asoma por arriba al girar */
    PERSONAJE_HOJA_POSTE = 119,           /* gira en el poste, que es el 131 */
    PERSONAJE_FLECHAS_ABAJO = 120,        /* trampas, hacia donde disparan */
    PERSONAJE_FLECHAS_DERECHA = 121,
    PERSONAJE_FLECHAS_IZQUIERDA = 122,
    PERSONAJE_PLANTA_GAS = 123,
    PERSONAJE_BOLA_PINCHOS_ROJA = 124,
    PERSONAJE_CUCHILLOS_MARRON = 125,
    PERSONAJE_MONJE_GRIS = 126,           /* le sale fuego de un libro */
    PERSONAJE_CREADOR = 128,              /* no se ven: van poniendo enemigos (ATAQUE_CREA) */
    PERSONAJE_CREADOR2 = 129,
    PERSONAJE_CREADOR3 = 130,
    PERSONAJE_HACHA_ABAJO = 134,
    PERSONAJE_HACHA_IZQUIERDA = 135,
    PERSONAJE_HACHA_DERECHA = 136,
    PERSONAJE_FUENTE = 137,               /* la fuente de sangre (Kain_AgarraFuente) */
    PERSONAJE_ALTAR = 138,                /* el que sacrifica en CASILLA_ALTAR (Kain_EmpiezaSacrificio) */
    PERSONAJE_BOLA_ROJA = 139,            /* no sale en ningun mapa */
    PERSONAJE_FUEGO_DERECHA = 141,        /* trampas, como las de flechas */
    PERSONAJE_FUEGO_IZQUIERDA = 142,
    PERSONAJE_DEMONIO_MORADO = 143,       /* los que trae Azimuth (Azimuth_LlamaAyudante) */
    PERSONAJE_FUEGO_ABAJO = 144,
    PERSONAJE_PLANTA_PINCHOS = 145,       /* a los cuatro lados */
    PERSONAJE_BABOSA = 152,               /* en los mapas solo hace de creador */
    PERSONAJE_CUCHILLOS_MORADO = 153,
    PERSONAJE_ESPECTRO_NARANJA = 154,
    PERSONAJE_ESPECTRO_MORADO = 155,
    PERSONAJE_MOEBIUS = 157,
    PERSONAJE_CAMA = 158,                 /* de aqui a PERSONAJE_CAMA_ULTIMA, gente dormida */
    PERSONAJE_CAMA_ULTIMA = 163,
    PERSONAJE_OSITO = 168,                /* el que manda Elzevir y revienta (Elzevir_LlamaAyudante) */
    PERSONAJE_ESPECTRO_GRIS = 169,
    PERSONAJE_ESQUELETO_VERDE = 172,      /* los que Mortanius hace aparecer junto a Kain */
    PERSONAJE_UNSPOKEN = 173,
    PERSONAJE_HACHA_ARRIBA2 = 178,        /* las mismas cuatro, girando al reves */
    PERSONAJE_HACHA_ABAJO2 = 179,
    PERSONAJE_HACHA_IZQUIERDA2 = 180,
    PERSONAJE_HACHA_DERECHA2 = 181,
    PERSONAJE_ESQUELETO_ROJO = 184,       /* los tres se vuelven a levantar */
    PERSONAJE_ESQUELETO_ROJO_ESCUDO = 185,
    PERSONAJE_ESQUELETO_ROJO_HACHA = 186,
    PERSONAJE_MUNECO_DISPARA = 187,       /* el mismo dibujo que PERSONAJE_MUNECO */
    PERSONAJE_MOEBIUS_ESCENA = 190,       /* el que habla con William en la seccion 31 (William_Avanza) */
    PERSONAJE_MONJE_NEGRO = 191,
    PERSONAJE_MALEK_ESCENA = 195,         /* el que aparece en la escena de antes de VIDEO_ACT10 (Voz_SigueEscena) */
    PERSONAJE_ASESINO = 198               /* el que remata a Kain cuando cae en el prologo (Kain_Muere) */
};

/* g_jefe: contra quien es la lucha del mapa 5 (Jefe_Prepara). El 6 no lo usa nadie */
enum {
    JEFE_NINGUNO,
    JEFE_NUPRAPTOR,     /* en la seccion 0 */
    JEFE_AZIMUTH,       /* 2 */
    JEFE_ELZEVIR,       /* 7 */
    JEFE_MALEK,         /* 1 */
    JEFE_MOEBIUS,       /* de la 3 a la 6, y la 16 */
    JEFE_MORTANIUS = 7, /* 10 */
    JEFE_UNSPOKEN,      /* 12 */
    JEFE_DEJOULE,       /* 20, con Bane */
    JEFE_WILLIAM        /* 21 y 31 */
};

/* Objeto.estado: lo que hace (Objeto_Avanza) */
enum {
    OBJETO_ANDA,           /* segun su modo */
    OBJETO_ATACA = 2,
    OBJETO_ATACA2,         /* con su segundo ataque */
    OBJETO_ATACA3,         /* solo lo hace Malek (Malek_RepiteAtaque) */
    OBJETO_EMPUJADO = 6,
    OBJETO_SITIO,          /* hace ANIM_SITIO sin moverse de donde esta */
    OBJETO_ATURDIDO,
    OBJETO_CAE,            /* muere */
    OBJETO_FUERA = 0x19,   /* ya no esta */
    OBJETO_LIBRE = 0xFF    /* sitio libre: la lista acaba en el primero */
};

/* Objeto.anim: su animacion (columna de g_tipos_animaciones y de las tablas g_personajes_) */
enum {
    ANIM_ANDA,
    ANIM_ATACA,
    ANIM_ATACA2,
    ANIM_ATACA3,
    ANIM_QUIETO,    /* la usa Kain al poseer a uno (Kain_CalculaCuadrosAjenos) */
    ANIM_EMPUJADO,
    ANIM_SITIO,     /* lo que hace cada uno sin moverse; las trampas golpean con ella */
    ANIM_ATURDIDO,
    ANIM_CAE
};

/* Objeto.modo: como se mueve mientras anda (OBJETO_ANDA; Objeto_Avanza) */
enum {
    MODO_SITIO,          /* se queda haciendo ANIM_SITIO y golpea alrededor: las trampas */
    MODO_ACECHA,         /* espera a que Kain entre en su zona (Objeto_AcechaEnZona) */
    MODO_RUTA,           /* da vueltas por los cuatro puntos de su ruta */
    MODO_ZONA,           /* no sale del rectangulo que marca su ruta (Objeto_VuelveASuZona) */
    MODO_VA_Y_VIENE,     /* entre dos puntos, y en cada uno hace ANIM_SITIO unas veces */
    MODO_PERSIGUE,       /* a Kain (Objeto_PersigueKain) */
    MODO_ANDA,           /* hasta donde lo mandan, sin atacar (Objeto_MandaA) */
    MODO_SITIO_LIBRE,    /* como MODO_SITIO, sin golpear y sin ocupar su casilla */
    MODO_ELZEVIR,        /* como MODO_ZONA, pero cada 120 vueltas va a por Kain */
    MODO_SOLO_PASOS,     /* solo da pasos hacia su destino: Bane (Jefe_Prepara) */
    MODO_CERCANO = 20,   /* en una batalla: a por el mas cercano del otro bando (Objeto_PersigueCercano) */
    MODO_SENALADO,       /* o a por uno senalado (Objeto_PersigueSenalado) */
    MODO_RETIRADO = 0xFD, /* Objeto_Retira */
    MODO_NADA = 0xFF     /* ni anda ni ataca */
};

/* Objeto.ataque y Objeto.ataque2: la clase de sus dos ataques (Objeto_EligeAtaque) */
enum {
    ATAQUE_NINGUNO,
    ATAQUE_CERCA,          /* golpea al que tiene delante */
    ATAQUE_DISPARA = 4,    /* si esta en linea recta con el (Objeto_EstaAlineado) */
    ATAQUE_CREA,           /* pone a otro a su lado (Objeto_CreaCerca) */
    ATAQUE_SALTA_A_KAIN,   /* se desvanece y aparece junto a Kain (Objeto_SaltaJuntoAKain) */
    ATAQUE_SALTA_AL_AZAR   /* o en una casilla al azar (Objeto_SaltaAlAzar) */
};

/* Objeto.fase: por donde va su salto de un sitio a otro */
enum { FASE_NINGUNA, FASE_VA_A_KAIN, FASE_LLEGA_A_KAIN, FASE_VA_AL_AZAR, FASE_LLEGA_AL_AZAR };

/* Objeto.banderas, en bits: como es y lo que le pasa */
enum {
    BANDERA_LANZA = 1,             /* Kain dispara como el cuando lo posee (Kain_EntraEnObjeto) */
    BANDERA_DESPELLEJA = 8,        /* FLAY lo despelleja en vez de reventarlo, y muere con el sonido FLAY.VAG */
    BANDERA_OCUPA = 0x20,          /* esta en juego y ocupa su casilla (Objeto_MarcaCasillas) */
    BANDERA_FANTASMA = 0x80,       /* un muerto que ha vuelto (Objeto_RevisaQuitados): con media vida y sangre azul,
                                    * hiere a la niebla y quita energia en vez de vida (Kain_RecibeGolpe) */
    BANDERA_METAL = 0x100,         /* sus golpes suenan a metal (Sonido_TocaChoque) */
    BANDERA_TRAMPA = 0x200,        /* nadie la persigue ni la golpea, y los proyectiles la atraviesan */
    BANDERA_REAPARECE = 0x400,     /* al morir no se apunta en g_objetos_quitados (Objeto_Desaparece) */
    BANDERA_LEVANTADO = 0x800,     /* los zombis, cuando ya estan de pie (Objeto_Anima) */
    BANDERA_YA_DISPARO = 0x1000,   /* en este ataque (Objeto_Dispara) */
    BANDERA_REVIENTA = 0x2000,     /* hiere a Kain con solo tocarlo, y revienta (Kain_PruebaCasilla) */
    BANDERA_SOLO_DIA = 0x4000,     /* de noche se va (Objeto_QuitaSegunHora) */
    BANDERA_SOLO_NOCHE = 0x8000,   /* y este, cuando deja de ser de noche */
    BANDERA_INVISIBLE = 0x10000,   /* no se dibuja (Escena_ArmaLista) */
    BANDERA_INVULNERABLE = 0x20000, /* ni los golpes ni los proyectiles le hacen nada */
    BANDERA_RECONOCE = 0x100000    /* no lo enganan ni FORMA_DISFRAZ ni BEGUILE (Objeto_PersigueKain) */
};

/* Objeto.clase: que clase de personaje es. La dicen los sonidos de sus golpes y de su muerte
 * (Sonido_TocaGolpeObjeto y Sonido_TocaMuerteObjeto) y lo que le hacen los hechizos
 * (Hechizo_AlcanzaObjeto). De la 2 y la 6 solo se sabe que suenan con DEMR.VAG */
enum {
    CLASE_GENTE,        /* STUN la aturde, CONTROL la posee y el disfraz la engana */
    CLASE_NO_MUERTO,    /* no sigue a Kain si lleva ARMADURA_HUESO; muere con MDEATH.VAG */
    CLASE_JEFE = 3,     /* ni lo hieren los proyectiles ni cuenta como muerte */
    CLASE_GENTE_CIEGA,  /* gente que solo ve lo que tiene delante (Objeto_PersigueSiVe) */
    CLASE_METAL,        /* suena siempre a metal */
    CLASE_TORCH = 7,    /* gente que grita con TORCH1, TORCH2 o FTORCH1.VAG (Sonido_TocaTorch); no se puede poseer */
    CLASE_SNOR = 9      /* suena SNOR05.VAG (Sonido_TocaSnor); tampoco se puede poseer */
};

/* Objeto.sangre: su color y lo que hace al beberla (Particula_PreparaSangre, Particula_Avanza) */
enum {
    SANGRE_NINGUNA,
    SANGRE_ROJA,    /* da vida */
    SANGRE_NEGRA,   /* la quita */
    SANGRE_VERDE,   /* envenena */
    SANGRE_AZUL     /* da energia */
};

/* Objeto.efecto y SistemaParticulas.tipo: lo que le pasa a su cuerpo (Objeto_RecibeAtaque). Desde
 * el 2, con particulas */
enum {
    CUERPO_ENTERO,          /* en SistemaParticulas.tipo, Kain convertido en niebla */
    CUERPO_PARPADEA,        /* SPDEATH: parpadea 90 vueltas y desaparece (Hechizo_RemataObjeto) */
    CUERPO_BEBIDO = 3,      /* su sangre va hasta Kain (BLDGOUT, o si la bebe) */
    CUERPO_SANGRA,          /* por un golpe */
    CUERPO_REVIENTA,
    CUERPO_VUELVE,          /* CUERPO_ESTALLA cuando ya vuelve hacia Kain (Particula_MueveCuerpo) */
    CUERPO_SE_DESHACE,      /* PUTRESCE */
    CUERPO_IMPLOTA = 9,     /* IMPLODE */
    CUERPO_ESTALLA,         /* como CUERPO_REVIENTA, y luego va hacia Kain; no lo pone nadie */
    CUERPO_DESPELLEJADO,    /* queda en pie sin piel hasta que cae (g_despelleja_cuadros) */
    CUERPO_TROZOS,          /* ENERBOLT o FORMA_ESPADA_ALMAS: seis trozos (g_trozos) */
    CUERPO_SE_DESPELLEJA,   /* FLAY; acaba en CUERPO_DESPELLEJADO */
    CUERPO_SANGRA_A_KAIN,   /* CUERPO_SANGRA con ARMADURA_CARNE: luego pasa a CUERPO_SANGRE_VA */
    CUERPO_ARDE,            /* FORMA_ESPADA_FUEGO */
    CUERPO_SANGRE_VA        /* y la sangre va hasta Kain */
};

/* Objeto.quitado: que queda de el al desaparecer (Objeto_Desaparece y Escena_ArmaLista). Cuando
 * muere es el CUERPO_ que tenia */
enum {
    QUITADO_NO,
    QUITADO_CUERPO = 4,      /* su cuerpo, que se va desvaneciendo */
    QUITADO_NADA,            /* ya se ha desvanecido */
    QUITADO_DESPELLEJADO = 11
};

/* Efecto.tipo y Kain.tipo_efecto: los proyectiles. Los de Kain se llaman como su archivo .SDR
 * (Hechizo_Elige y Sprite_CargaProyectil) */
enum {
    PROYECTIL_STUN,
    PROYECTIL_SPWRACK,
    PROYECTIL_BLDGOUT,
    PROYECTIL_SPDEATH,
    PROYECTIL_ENERBOLT,
    PROYECTIL_SLOWCHAR,
    PROYECTIL_CONTROL,
    PROYECTIL_FLAY,
    PROYECTIL_IMPLODE,
    PROYECTIL_PUTRESCE,
    PROYECTIL_AZIMUTH,         /* desde aqui, los que lanzan los personajes (Efecto_LanzaObjeto) */
    PROYECTIL_ELZEVIR,
    PROYECTIL_DEMONIO_GRIS,
    PROYECTIL_MALEK,           /* el abanico de Malek_DisparaAbanico */
    PROYECTIL_MALEK2,
    PROYECTIL_TENTACULOS,
    PROYECTIL_CUCHILLO_BLANCO,
    PROYECTIL_CUERVO,          /* los dos de PERSONAJE_ESPANTAPAJAROS */
    PROYECTIL_CUERVO2,
    PROYECTIL_CUCHILLO_MORADO,
    PROYECTIL_ESPECTRO_NARANJA,
    PROYECTIL_FLECHA_ABAJO,
    PROYECTIL_FLECHA_DERECHA,
    PROYECTIL_FLECHA_IZQUIERDA,
    PROYECTIL_PINCHO,          /* el de PERSONAJE_PLANTA_PINCHOS */
    PROYECTIL_GAS,             /* el de PERSONAJE_PLANTA_GAS */
    PROYECTIL_MOEBIUS,
    PROYECTIL_ESPECTRO,        /* de PERSONAJE_ESPECTRO_GRIS y PERSONAJE_ESPECTRO_MORADO */
    PROYECTIL_FUEGO_DERECHA,
    PROYECTIL_FUEGO_IZQUIERDA,
    PROYECTIL_FUEGO_ABAJO,
    PROYECTIL_BOLA_ROJA,
    PROYECTIL_DEJOULE,
    PROYECTIL_SANGRE,
    PROYECTIL_PUA,             /* sale a los ocho lados a la vez */
    PROYECTIL_MUNECO,
    PROYECTIL_CUCHILLO_ROJO,
    PROYECTIL_CUCHILLO_MARRON,
    PROYECTIL_BARRIDO = 0xF8,  /* el de Malek (Malek_EmpiezaBarrido) */
    PROYECTIL_CORRO_DEJOULE,   /* DeJoule_LanzaCorro */
    PROYECTIL_FILA,            /* las filas de Nupraptor (Nupraptor_LanzaFila): estos se apagan y vuelven */
    PROYECTIL_FILA_FIJA,       /* y estos no */
    PROYECTIL_CORRO_NUPRAPTOR, /* Nupraptor_LanzaCorro */
    PROYECTIL_MANCHA = 0xFE    /* lo que deja PUTRESCE en el suelo (Efecto_PreparaMancha) */
};

/* Efecto.estado, menos en lo de Nupraptor y DeJoule */
enum {
    EFECTO_SALE,            /* Kain lo esta lanzando (Efecto_SigueLanzamiento) */
    EFECTO_VUELA,
    EFECTO_MANCHA,          /* PROYECTIL_MANCHA */
    EFECTO_BARRIDO = 12,    /* PROYECTIL_BARRIDO */
    EFECTO_LIBRE = 0xFF     /* sitio libre en g_efectos */
};

/* Efecto.estado en las filas de Nupraptor (Nupraptor_MueveFila y Nupraptor_DibujaFila) */
enum {
    FILA_EMPIEZA = 4,       /* aparece poco a poco */
    FILA_SE_VE,             /* entera: es cuando golpea */
    FILA_VUELVE = 7,        /* reaparece */
    FILA_SE_APAGA,
    FILA_APAGADA,
    FILA_GOLPEA_FIJA,       /* 26 cuadros, tras golpear a Kain con PROYECTIL_FILA_FIJA */
    FILA_GOLPEA,            /* lo mismo con PROYECTIL_FILA */
    FILA_SE_ACABA = 0x40    /* se apaga y deja libre su sitio */
};

/* Efecto.estado en el corro de Nupraptor (Nupraptor_MueveCorro) */
enum {
    CORRO_NUPRAPTOR_GIRA = 4,
    CORRO_NUPRAPTOR_SALE,   /* sale recto hacia fuera */
    CORRO_NUPRAPTOR_GIRA_AL_REVES
};

/* Efecto.estado en el corro de DeJoule, en bits (DeJoule_MueveCorro) */
enum {
    CORRO_DEJOULE_DENTRO = 0x10,     /* da vueltas a 45 pixeles de ella */
    CORRO_DEJOULE_FUERA = 0x20,      /* a 90, al reves */
    CORRO_DEJOULE_SE_ACABA = 0x40    /* al apagarse deja libre su sitio */
};

/* Efecto.banderas, en bits. Con los dos ultimos, ademas, da luz y al chocar suelta chispas y
 * explota (Efecto_Avanza) */
enum {
    PEGA_FRENA = 1,       /* deja a Kain lento (Kain_RecibeEfecto) */
    PEGA_NIEBLA = 2,      /* hiere tambien a la niebla */
    PEGA_ENERGIA = 8      /* quita energia en vez de vida: los de BANDERA_FANTASMA */
};

/* Objeto.ataque_banderas y Objeto.ataque2_banderas, en bits */
#define PEGA_VENENO 0x10 /* envenena a Kain (Kain_RecibeGolpe) */

/* EfectoKain.tipo: el hechizo que se dibuja sobre Kain (fila de g_propio_cuadros), con el nombre de
 * su archivo .SDR (Hechizo_Elige y Sprite_CargaHechizo) */
enum {
    PROPIO_HATE,
    PROPIO_LITENING,
    PROPIO_RESTORE,
    PROPIO_BLSHOWER,     /* y ANTITOXN */
    PROPIO_REPEL,
    PROPIO_DEATHMIX,
    PROPIO_LIGHT,
    PROPIO_TELEPORT,
    PROPIO_STOPTIME,
    PROPIO_ENERBANK
};

/* EfectoKain.estado: si su animacion esta en marcha (Hechizo_AnimaPropio) */
enum { MARCHA_SI, MARCHA_NO = 0xFF };

/* g_hechizo: los hechizos y los objetos que se usan, con el nombre de su archivo .SDR
 * (Sprite_CargaProyectil y Sprite_CargaHechizo) */
enum {
    HECHIZO_NINGUNO = -1,
    /* gastan energia */
    HECHIZO_HATE,
    HECHIZO_STUN,
    HECHIZO_SPWRACK,
    HECHIZO_BLDGOUT,
    HECHIZO_BLSHOWER,
    HECHIZO_SPDEATH,
    HECHIZO_LIGHT,
    HECHIZO_LITENING,
    HECHIZO_REPEL,
    HECHIZO_ENERBOLT,
    HECHIZO_SLOWCHAR,
    HECHIZO_CONTROL,
    HECHIZO_TELEPORT,
    /* objetos: gastan cargas */
    HECHIZO_FLAY,
    HECHIZO_DEATHMIX,
    HECHIZO_IMPLODE,
    HECHIZO_PUTRESCE,
    HECHIZO_ENERBANK,
    HECHIZO_RESTORE,
    HECHIZO_ANTITOXN,
    HECHIZO_STOPTIME
};

/* Inventario.equipo: 0x20 mas la forma del arma o 0x25 mas la armadura (Inventario_AbreEquipo) */
enum {
    EQUIPO_ESPADA = 0x20,
    EQUIPO_MAZA,
    EQUIPO_HACHA,
    EQUIPO_ESPADA_FUEGO,
    EQUIPO_ESPADA_ALMAS,
    EQUIPO_ARMADURA_HIERRO,
    EQUIPO_ARMADURA_HUESO,
    EQUIPO_ARMADURA_CAOS,
    EQUIPO_ARMADURA_CARNE,
    EQUIPO_ARMADURA_ESPECTRAL
};

/* Inventario_DaForma: en que puede convertirse Kain; es su sitio en la lista rapida de las formas
 * (g_rapidas_formas) */
enum {
    DA_FORMA_NORMAL,
    DA_FORMA_MURCIELAGO,
    DA_FORMA_LOBO,
    DA_FORMA_DISFRAZ,
    DA_FORMA_NIEBLA,
    DA_FORMA_BEGUILE /* el disfraz sin cambiar de forma (g_beguile) */
};

/* Las listas del inventario (Inventario_LeeLista). Las dos primeras son tambien las de los objetos
 * que se ponen en las listas rapidas */
enum { LISTA_HECHIZOS, LISTA_OBJETOS, LISTA_EQUIPO };

/* Los tres iconos del menu del inventario, de izquierda a derecha (g_iconos_lista) */
enum { ICONO_OBJETOS, ICONO_EQUIPO, ICONO_HECHIZOS };

/* Las tres listas rapidas (g_rapidas, Inventario_AbreRapida); g_hechizo_gasta, de cual salio el
 * hechizo elegido: con la primera gasta energia y con la segunda, cargas */
enum { RAPIDA_NINGUNA = -1, RAPIDA_HECHIZOS, RAPIDA_OBJETOS, RAPIDA_FORMAS };

/* Los cinco sitios de una lista rapida, que se dibujan en cruz (Inventario_AbreRapida). En un
 * sitio sin nada, g_rapidas guarda HUECO_VACIO */
enum {
    HUECO_NINGUNO = -1,
    HUECO_CENTRO,
    HUECO_ARRIBA,
    HUECO_DERECHA,
    HUECO_ABAJO,
    HUECO_IZQUIERDA,
    HUECO_VACIO = 0xFF
};

/* Varios botones a la vez (los de uno en uno, en psyq.h) */
#define PAD_CRUZ 0xF000   /* las cuatro direcciones */
#define PAD_FIGURAS 0xF0  /* triangulo, circulo, X y cuadrado */
#define PAD_SIN_CRUZ 0x9FF /* todos menos las direcciones */

/* Las 8 direcciones (g_paso_x y g_paso_y; las da Mando_Direccion) */
enum {
    DIR_ARRIBA,
    DIR_ARRIBA_DERECHA,
    DIR_DERECHA,
    DIR_ABAJO_DERECHA,
    DIR_ABAJO,
    DIR_ABAJO_IZQUIERDA,
    DIR_IZQUIERDA,
    DIR_ARRIBA_IZQUIERDA,
    DIR_NINGUNA
};

/* Hacia que lados cae un punto, en bits: con ellos g_direccion_signos da la direccion */
enum { LADO_ARRIBA = 1, LADO_ABAJO = 2, LADO_DERECHA = 4, LADO_IZQUIERDA = 8 };

/* g_mapa.tipos: lo que hace el suelo de cada casilla (Kain_PruebaCasilla, Kain_PisaSuelo y
 * Kain_SufreSuelo). Casi todas dejan en paz a la niebla: docs/MAPAS.md dice cuales no */
enum {
    CASILLA_LIBRE,
    CASILLA_PARED,
    CASILLA_AGUA,             /* quita 10; Kain se hunde y hace ondas (Kain_Dibuja) */
    CASILLA_QUEMA,            /* quita 30 y Kain echa humo */
    CASILLA_HIERE,            /* quita 10 */
    CASILLA_RECHAZA,          /* quita 5 y empuja hacia atras */
    CASILLA_TRASLADA_HIERE,   /* quita 10 y lleva a una casilla al azar */
    CASILLA_VUELO_PILARES,    /* empieza un vuelo a los Pilares */
    CASILLA_PARED_BAJA,       /* pared que se puede saltar */
    CASILLA_TRASLADA,         /* lleva a una casilla al azar */
    CASILLA_REJA_BAJA,        /* solo pasa la niebla, pero se puede saltar */
    CASILLA_CHARCO,           /* quita 5 al andar (Bane_PoneCharco) */
    CASILLA_REJA,             /* solo pasa la niebla */
    CASILLA_ALTAR,            /* Kain_OfreceEnAltar */
    CASILLA_FUENTE,           /* Kain_AgarraFuente */
    CASILLA_MANCHA,           /* la que deja PUTRESCE (Efecto_PreparaMancha) */
    CASILLA_ATRAPA_NIEBLA,    /* la niebla se queda parada en el centro */
    CASILLA_TIMEA,            /* el video TIMEA */
    CASILLA_TIMEB,            /* y TIMEB */
    CASILLA_RESBALA,
    CASILLA_EMPUJA,           /* y las 23 siguientes: DIR_ mas 8 veces la fuerza, de 0 a 2 */
    CASILLA_EMPUJA_ULTIMA = 43,
    CASILLA_GUARDAR,          /* Partida_MenuGuarda */
    CASILLA_BALIZA,           /* queda apuntada para volar a ella */
    CASILLA_VIDEO,            /* y las 15 siguientes: mas el numero del video, de ACT1 a ACT18 */
    CASILLA_VIDEO_ULTIMA = 61,
    CASILLA_VUELO_MAPA5,      /* empieza un vuelo a la seccion 24 del mapa 5 */
    CASILLA_ZONA = 80         /* de una zona cerrada (Zona_MarcaTodas) */
};

/* Lo que ademas del CASILLA_ que no deja pasar dicen Objeto_MiraCasilla y Kain_PruebaCasilla */
enum {
    HAY_ALIADO = 0x14,   /* uno al que no ataca */
    HAY_ENEMIGO,         /* uno al que ataca; para Kain, cualquiera */
    HAY_BORDE            /* fuera del mapa */
};

/* g_tiempo y Mapa.particulas: lo que cae (Particula_MueveTiempo) */
enum { TIEMPO_NADA, TIEMPO_LLUVIA, TIEMPO_NIEVE, TIEMPO_FUEGO };

/* Hechizo_FrenaObjetos: a quien frena STOPTIME */
enum {
    FRENA_UNO,     /* al que se le dice */
    FRENA_EMPIEZA, /* a todos, y empieza la cuenta (g_stoptime) */
    FRENA_TODOS    /* a todos, y la cuenta sigue (Mapa_CargaSeccion) */
};

/* g_tramo_dia (Reloj_PoneTramo) */
enum { TRAMO_NOCHE, TRAMO_AMANECER, TRAMO_DIA, TRAMO_ANOCHECER };

/* g_luna, de 0 a 7: con esta aulla HOWL05.VAG (Reloj_Avanza) */
#define LUNA_LLENA 4

/* CasillaEspecial.tipo: lo que pasa al pisarla (Casilla_Activa) */
enum {
    ESPECIAL_VIAJE = 1,      /* lleva a otro sitio (Kain_Viaja) */
    ESPECIAL_VOZ = 3,        /* dice algo; con imagen, ademas la ensena (IMAGEN_VP) */
    ESPECIAL_REGLA,          /* cambia algo del mapa (Regla_Aplica) */
    ESPECIAL_VIAJE_TRUCO,    /* un viaje secreto: solo si el ultimo truco hecho es TRUCO_VIDEOS (g_truco) */
    ESPECIAL_VIAJE_DESTELLO, /* un viaje a mitad de un destello (Kain.teleport) */
    ESPECIAL_IMAGEN          /* ensena una imagen (IMAGEN_MVP) y dice algo */
};

/* Kain.teleport: el viaje de ESPECIAL_VIAJE_DESTELLO */
enum {
    TELEPORT_NO,
    TELEPORT_DESTELLA, /* ha empezado el destello (Kain_EmpiezaDestello) */
    TELEPORT_VIAJA     /* esta a la mitad: ya puede llevarlo su casilla (Kain_Destella) */
};

/* g_imagen_visible: la imagen que ha pedido una casilla especial, con el nombre de su archivo */
enum {
    IMAGEN_NINGUNA,
    IMAGEN_VP, /* Pantalla_MuestraVP */
    IMAGEN_MVP /* Pantalla_MuestraMVP */
};

/* Regla.flags, en bits: cuando se aplica. Sin ninguno, al pisar su casilla (Casilla_Activa) */
enum {
    ACTIVA_PROYECTIL = 1, /* al darle un proyectil (Efecto_ChocaAlrededor) */
    ACTIVA_DELANTE = 2,   /* al golpear con ella delante (Kain_ActivaDelante) */
    ACTIVA_LUNA = 4       /* sola, las noches de luna llena (Regla_RevisaLuna) */
};

/* Regla.estado, en bits (Regla_Aplica) */
enum {
    REGLA_UNA_VEZ = 1, /* una vez puesta, no se quita */
    REGLA_SECRETO = 2, /* cuenta como un secreto */
    REGLA_PUESTA = 4
};

/* Que hacer con una senal (Senal_Cambia, Luz_CambiaGrupo) */
enum { SENAL_APAGA, SENAL_ENCIENDE, SENAL_INVIERTE };

/* Recogida.estado: lo que da (Inventario_RecogeDelSuelo) */
enum {
    RECOGIDA_VIDA_10,
    RECOGIDA_VIDA_20,
    RECOGIDA_VIDA_30,
    RECOGIDA_ENERGIA_MAX, /* sube la energia maxima en 10 */
    RECOGIDA_ENERGIA_80,
    RECOGIDA_ENERGIA_160,
    RECOGIDA_ENERGIA_240,
    RECOGIDA_ENERGIA_320,
    RECOGIDA_ENERGIA_400,
    RECOGIDA_VIDA_MAX,    /* sube la vida maxima en 10 */
    RECOGIDA_TESORO,      /* el objeto que dice g_mapa.tesoros[0]; los otros dos, [1] y [2] */
    RECOGIDA_TESORO2,
    RECOGIDA_TESORO3,
    RECOGIDA_HECHA = 0xFF /* ya no esta */
};

/* Zona.estado; es tambien cual de los tres dibujos de Zona.valor toca */
enum { ZONA_ENTERA, ZONA_ACTIVADA, ZONA_ABIERTA };

/* Zona.vuela: hacia donde sale despedida, si la rompe el hacha (Zona_Golpea) */
enum { VUELA_NO, VUELA_IZQUIERDA = 4, VUELA_DERECHA };

/* Luz.modo y Luz_Ilumina, en bits. Sin ninguno de los cuatro ultimos, un haz hacia la izquierda */
enum {
    ALUMBRA_CON_FUEGO = 2,   /* la enciende la espada de fuego (Luz_BuscaApagada) */
    ALUMBRA_COLOR_FUERA = 4, /* con el color de la luz de fuera (g_luz_fuera_r) */
    ALUMBRA_CUADRO = 8,      /* un rectangulo */
    ALUMBRA_ARRIBA = 0x10,   /* un haz que se abre hacia arriba */
    ALUMBRA_ABAJO = 0x20,
    ALUMBRA_DERECHA = 0x40
};

/* Luz.estado, en bits */
enum {
    LUZ_AL_REVES = 1, /* encendida cuando su senal esta quitada (Mapa_AplicaSenales) */
    LUZ_ENCENDIDA = 2
};

/* Luz.parpadeo. De 1 a 4, ilumina una de cada parpadeo + 2 veces (Luz_CuentaParpadeo) */
enum {
    PARPADEO_NUNCA,     /* no ilumina */
    PARPADEO_FIJA = 5,  /* ilumina siempre */
    PARPADEO_TIEMBLA    /* siempre, pero cada vez solo en algunas casillas (Luz_IluminaCercanas) */
};

/* ElementoEscena.id: que es (Escena_Dibuja). Menos que ELEMENTO_KAIN, un personaje de
 * g_mapa.objetos; lo demas, su bit mas el numero que tiene en su tabla */
enum {
    ELEMENTO_KAIN = 0xFF,
    ELEMENTO_ZONA = 0x100,
    ELEMENTO_RECOGIDA = 0x200,
    ELEMENTO_EFECTO = 0x400,
    ELEMENTO_LUZ = 0x800
};

/* ElementoEscena.banderas, en bits: que hay que dibujar de un personaje (Escena_ArmaLista) */
enum {
    ESCENA_SE_VE = 1, /* a el */
    ESCENA_EFECTO = 2 /* lo que le pasa (Objeto.efecto). Este no lo mira nadie */
};

/* g_altar: la ofrenda de sangre en un altar (Kain_OfreceEnAltar) */
enum {
    ALTAR_NO,
    ALTAR_PISA,      /* Kain acaba de pisarlo (Kain_SufreSuelo) */
    ALTAR_SACRIFICA, /* sacrifica el cuerpo que mueve (Kain_EmpiezaSacrificio) */
    ALTAR_ACABA,     /* al acabar la cuenta vuelve a su cuerpo */
    ALTAR_HECHO      /* ha dado su sangre: nada mas hasta que salga de la casilla */
};

/* g_formas_gastan, en bits: lo que gasta energia mientras dura (Kain_GastaEnergia) */
enum {
    GASTA_LOBO = 1,
    GASTA_DISFRAZ = 2, /* y BEGUILE */
    GASTA_NIEBLA = 4
};

/* Juego_HaceTruco y g_truco: los trucos del mando, en el orden de g_trucos_botones */
enum {
    TRUCO_NINGUNO = -1,
    TRUCO_VIDEOS, /* poder ver todos los videos. Hace funcionar tambien ESPECIAL_VIAJE_TRUCO */
    TRUCO_VIDA,   /* toda la vida */
    TRUCO_ENERGIA /* toda la energia */
};

/* Los videos, con el nombre de su archivo, en el orden de g_videos_nombre. Hasta VIDEO_TIMEB son
 * tambien el numero de la transicion que los pone (Juego_HaceTransicion) */
enum {
    VIDEO_ACT1,
    VIDEO_ACT2,
    VIDEO_ACT4,
    VIDEO_ACT7,
    VIDEO_ACT8,
    VIDEO_ACT10,
    VIDEO_ACT11,
    VIDEO_ACT12,
    VIDEO_ACT13,
    VIDEO_ACT14,
    VIDEO_ACT14B,
    VIDEO_ACT15,
    VIDEO_ACT15B,
    VIDEO_ACT16,
    VIDEO_ACT17,
    VIDEO_ACT18,
    VIDEO_TIMEA,
    VIDEO_TIMEB,
    VIDEO_NUPFIN, /* y los 7 siguientes: mas un DESTINO_ (Video_PoneVuelo) */
    VIDEO_MALFIN,
    VIDEO_ORACFIN,
    VIDEO_EDENFIN,
    VIDEO_AVERFIN,
    VIDEO_WILLFIN,
    VIDEO_VORFIN,
    VIDEO_PILLFIN,
    VIDEO_PAN46, /* y los 3 siguientes: mas un EXTRA_ (Video_PoneExtra) */
    VIDEO_ACTIVIS,
    VIDEO_LOGO,
    VIDEO_SKLOGO
};
enum { EXTRA_PAN46, EXTRA_ACTIVIS, EXTRA_LOGO, EXTRA_SKLOGO };

/* g_final: cual de los dos finales toca, con el nombre de la imagen que sale detras de sus
 * creditos (Creditos_CargaFondo) */
enum { FINAL_NO, FINAL_VICTORY1, FINAL_VICTORY2 };

/* Que frases ensenan los creditos (Creditos_Muestra) */
enum {
    CREDITOS_PARTIDA, /* las de la partida que ha acabado (g_frases_final) */
    CREDITOS_AUTORES  /* las de quien hizo el juego (g_frases_creditos) */
};

/* Los sitios del mapa: adonde vuela Kain (g_destino) y adonde lo manda la historia (g_objetivo).
 * Los nombres salen de los de sus videos: VIDEO_NUPFIN mas el numero */
enum {
    DESTINO_NUPRAPTOR,
    DESTINO_MALEK,
    DESTINO_ORACULO,
    DESTINO_EDEN,
    DESTINO_AVERNUS,
    DESTINO_WILLENDORF,
    DESTINO_VORADOR,
    DESTINO_PILARES,
    DESTINO_NINGUNO
};

/* Los mismos sitios en el orden de la historia (Plano_PoneObjetivo, Plano_DescubreSecciones) */
enum {
    OBJETIVO_PILARES = 1,
    OBJETIVO_NUPRAPTOR,
    OBJETIVO_MALEK,
    OBJETIVO_ORACULO,
    OBJETIVO_VORADOR,
    OBJETIVO_EDEN,
    OBJETIVO_AVERNUS,
    OBJETIVO_WILLENDORF
};

/* Plano_Muestra */
enum {
    PLANO_IMAGEN,   /* no es un mapa: la imagen de una casilla especial */
    PLANO_ZONA,     /* lo que hay alrededor de Kain */
    PLANO_VIAJE,    /* el mapa del mundo, para elegir adonde volar */
    PLANO_SECCIONES /* el mapa del mundo */
};

/* Mapa_CargaSeccion, el tercer parametro: que lee otra vez */
enum {
    CARGA_NORMAL,   /* lo que cambia */
    CARGA_TEXTURAS, /* todas las texturas: las ha tapado un menu */
    CARGA_TODO      /* y la seccion, aunque sea la misma */
};

/* Mapa_CargaSeccion, el cuarto parametro: la cancion */
enum {
    CANCION_SI_CAMBIA,
    CANCION_SIEMPRE,
    CANCION_APUNTA /* no la empieza: la deja en g_cancion */
};

/* g_vuelve_de: de donde se vuelve al recargar la seccion (Mapa_CargaSeccion) */
enum {
    VUELVE_NO,        /* de ningun sitio: acaba de entrar */
    VUELVE_MENU,      /* de las opciones o de guardar la partida */
    VUELVE_INVENTARIO
};

/* PeticionCD.estado (Pill_AvanzaPeticion) */
enum {
    PETICION_LIBRE,
    PETICION_PEDIDA,
    PETICION_BUSCA, /* el lector va hacia su sitio del disco */
    PETICION_LEE,
    PETICION_FALLA  /* ha dado un error: se repite desde el principio */
};

/* g_marcador_cambios, en bits: que hay que volver a dibujar (Marcador_DibujaCambios) */
enum {
    CAMBIO_VIDA = 1,
    CAMBIO_VIDA_MAX = 2,
    CAMBIO_ENERGIA = 4,
    CAMBIO_ENERGIA_MAX = 8,   /* el tramo de energia que se esta llenando (PARTE_TRAMO) */
    CAMBIO_SANGRE = 0x10,     /* PARTE_SANGRE */
    CAMBIO_SALPICADURA = 0x20 /* PARTE_SALPICADURA */
};

/* g_resultados; entre parentesis, como los llaman los creditos (Creditos_RellenaDatos) */
enum {
    RESULTADO_MUERTES,      /* SLAYINGS */
    RESULTADO_COMIDAS,      /* MEALS */
    RESULTADO_MUTILACIONES, /* MUTILATIONS */
    RESULTADO_SECRETOS,     /* SECRETS */
    RESULTADO_DIAS,
    RESULTADO_HORA,         /* de 0 a 23 */
    RESULTADO_RANGO         /* PRESTIGE: de WHELP, 0, a DEVOURER OF WORLDS, 10 */
};

/* g_opcion: el menu de opciones (Opciones_AbreMenu) */
enum {
    OPCION_PLANO,
    OPCION_VIDEOS,
    OPCION_RESULTADOS,
    OPCION_CARGAR,
    OPCION_BOTONES,
    OPCION_VOLUMEN,
    OPCION_CREDITOS,
    OPCION_SALIR
};

/* g_opcion_volumen, g_ajustes y g_volumen_dibujado: el menu del volumen (Opciones_AbreVolumen) */
enum { VOLUMEN_VOCES, VOLUMEN_MUSICA, VOLUMEN_SALIR };

/* g_opcion_boton y g_botones_elegidos: el menu de los botones (Opciones_AbreBotones) */
enum { BOTON_ATAQUE, BOTON_HECHIZO, BOTON_ACCION, BOTON_FORMAS, BOTON_SALIR };

/* Lo que lleva dibujado cada boton (Opciones_AsignaBoton) */
enum { FIGURA_CUADRADO, FIGURA_X, FIGURA_CIRCULO, FIGURA_TRIANGULO };

/* Las opciones de la pantalla de inicio (Juego_MuestraInicio) */
enum {
    INICIO_EMPEZAR,
    INICIO_OPCIONES,
    INICIO_VIDEOS,
    INICIO_NINGUNA /* se dibuja sin marcar ninguna */
};

/* Los avisos, que son las imagenes ERROR_1.TIM a ERROR_14.TIM (Partida_MuestraAviso). Lo que dice
 * cada uno se sabe por cuando sale y por lo que hace el juego con la respuesta */
enum {
    AVISO_SIN_TARJETA,
    AVISO_SIN_FORMATO,
    AVISO_FORMATO,         /* si de verdad se le da formato */
    AVISO_RANURA,          /* cual de las dos tarjetas */
    AVISO_LLENA,
    AVISO_GUARDAR = 6,     /* si se quiere guardar la partida */
    AVISO_FALLO,
    AVISO_SIN_PARTIDAS,
    AVISO_ALTAR,           /* si Kain da su sangre */
    AVISO_TELEPORT,        /* si usa ese hechizo */
    AVISO_REEMPLAZAR,      /* si se borra lo que hay */
    AVISO_FORMA,           /* convertido en otra cosa no se abren los menus */
    AVISO_PARTIDA_DANADA
};

/* Partida_MuestraAviso, el segundo parametro: donde sale */
enum {
    AVISA_EN_MENU,
    AVISA_EN_JUEGO,
    AVISA_SIN_PREGUNTAR /* en el juego y sin respuestas: solo espera un boton */
};

/* Lo que se contesta a un aviso (g_aviso_respuesta). Tambien, si se ha cancelado un menu */
enum {
    RESPUESTA_CANCELAR,
    RESPUESTA_SI,
    RESPUESTA_NO,
    RESPUESTA_RANURA1,
    RESPUESTA_RANURA2,
    RESPUESTA_BORRAR,
    RESPUESTA_REPETIR
};

/* Como esta una tarjeta de memoria (g_tarjeta1, g_tarjeta2, Tarjeta_PideEstado, Tarjeta_MiraPuerto) */
enum {
    TARJETA_SIN_MIRAR,
    TARJETA_FALLA,       /* no hay o no contesta */
    TARJETA_NUEVA = 3,   /* la acaban de poner */
    TARJETA_CABE,        /* hay sitio para la partida */
    TARJETA_TIENE,       /* ya tiene la partida */
    TARJETA_LA_MISMA,    /* la de antes, y se lee bien */
    TARJETA_LLENA,
    TARJETA_SIN_FORMATO
};

/* El aviso que ha llegado de la tarjeta de memoria (Tarjeta_EsperaSw, Tarjeta_EsperaHw) */
enum {
    LLEGA_FIN,    /* EvSpIOE */
    LLEGA_ERROR,  /* EvSpERROR */
    LLEGA_TIEMPO, /* EvSpTIMOUT */
    LLEGA_NUEVA   /* EvSpNEW */
};

/* g_archivos_estado: de quien es cada archivo de la tarjeta */
enum { ARCHIVO_LIBRE, ARCHIVO_NUESTRO, ARCHIVO_AJENO };

/* g_partida_hecho: que ensena el menu de las partidas ademas del fondo (Partida_DibujaMenu) */
enum {
    HECHO_NADA,
    HECHO_GUARDADA,
    HECHO_CARGADA,
    HECHO_LISTA,     /* solo la lista de archivos */
    HECHO_LISTA_SOLA /* una sola vez */
};

/* Los carteles de WAITING.TIM (Partida_DibujaCartel); lo que dicen se sabe por cuando salen */
enum {
    CARTEL_MIRANDO,  /* mientras busca las tarjetas */
    CARTEL_FORMATO,  /* mientras da formato */
    CARTEL_GUARDANDO = 3,
    CARTEL_CARGANDO,
    CARTEL_CARGADA,
    CARTEL_GUARDADA
};

/* Para que se mira la tarjeta (Partida_EligeTarjeta) */
enum { PARA_ELEGIR, PARA_GUARDAR, PARA_CARGAR, PARA_BORRAR };

/* Para que se elige un archivo de la lista (Partida_EligeEntrada) */
enum { ENTRADA_GUARDAR, ENTRADA_CARGAR, ENTRADA_BORRAR };

/* Lo que puede sonar en streaming (Audio_Empieza, g_audio_tipo) */
enum {
    AUDIO_MUSICA, /* SONGnn.VAG */
    AUDIO_VOZ,    /* AVnnnn.FAG */
    AUDIO_FICHA   /* DESnn.FAG: lo que dice de un objeto o un hechizo su ficha del inventario (Voz_PoneDes) */
};

/* En la cola de las voces (g_voces), los numeros desde aqui son de AUDIO_FICHA */
#define VOZ_FICHA 0x200

/* Voz_EncolaAviso: de que habla Kain la primera vez que pasa */
enum {
    COMENTA_VIDA_MAX,    /* sube su vida maxima */
    COMENTA_ENERGIA_MAX, /* sube su energia maxima */
    COMENTA_TIEMPO,      /* llueve, nieva o cae fuego */
    COMENTA_HORA         /* se hace de noche o de dia */
};

/* Pantalla_MuestraFija: las pantallas fijas, con el nombre de su archivo */
enum { FIJA_ATRACTNS, FIJA_FEATURE, FIJA_CONCEPT, FIJA_KAINLOG2 };

/* Marcador_CargaImagenes: que carga */
enum {
    MARCADOR_TODO,
    MARCADOR_IMAGENES, /* GAME/GAM.ALL */
    MARCADOR_PARTES    /* las que se animan (Marcador_CargaPartes) */
};

/* Paleta_SubeAGrupo, el cuarto parametro: de quien es la paleta. Dice a que fila de la VRAM va */
enum {
    GRUPO_KAIN,
    GRUPO_PERSONAJES, /* una fila para cada plantilla (CHARnnnn.SHA) */
    GRUPO_CARTAS,     /* los tesoros (PCARDnn.SDR y SCARDnn.SDR) */
    GRUPO_HECHIZOS,   /* los hechizos y los proyectiles de Kain */
    GRUPO_LUCES       /* EFF000nn.SDR */
};

/* Paleta_SubeAGrupo, el tercer parametro, y Paleta_SubeConSombra: que colores son
 * semitransparentes */
enum {
    PALETA_NORMAL,       /* el 15, que es la sombra, y el 255 */
    PALETA_TRANSPARENTE, /* todos */
    PALETA_NIEBLA,       /* del 1 al 11, y esos dos (Sprite_CargaForma con FORMA_NIEBLA) */
    PALETA_SIN_SOMBRA,   /* todos, y el 15 no se ve */
    PALETA_ESPECTRAL     /* todos: la de Kain con ARMADURA_ESPECTRAL */
};

/* Paleta_Tine: de que color pone la sangre de la barra de vida (g_sangre_verde, g_sangre_negra) */
enum { TINTE_NINGUNO = -1, TINTE_VERDE, TINTE_NEGRO };

/* Los colores de una textura (GetTPage e Imagen_Carga) */
enum { COLORES_4BITS, COLORES_8BITS, COLORES_16BITS };

/* Como se mezcla con el fondo lo semitransparente (GetTPage, Imagen_Carga y g_huecos_modo): son los
 * cuatro modos de la GPU */
enum {
    MEZCLA_MITAD,      /* mitad y mitad */
    MEZCLA_SUMA,
    MEZCLA_RESTA,
    MEZCLA_SUMA_CUARTO /* suma un cuarto */
};

/* Los efectos de sonido, con el nombre de su archivo de PILL.BIG (Sonido_CargaTodos) */
enum {
    SONIDO_BATS,
    SONIDO_BLOODUP,
    SONIDO_BURN,
    SONIDO_CHOIR2,
    SONIDO_CLICK,
    SONIDO_DEMR,
    SONIDO_EXPLODE,
    SONIDO_FHIT1,
    SONIDO_FHIT2,
    SONIDO_FLAMESW,
    SONIDO_FLAMESW2,
    SONIDO_FLAY,
    SONIDO_HEARTB,
    SONIDO_MACE,
    SONIDO_MALDEATH,
    SONIDO_MDEATH,
    SONIDO_MDEATH2,
    SONIDO_MISSILE,
    SONIDO_PYRAMID,
    SONIDO_SOUL,
    SONIDO_SUCK,
    SONIDO_SWING,
    SONIDO_SWORD2,
    SONIDO_SWORD3,
    SONIDO_SWORD4,
    SONIDO_TELE,
    SONIDO_UNLOCK,
    SONIDO_VAE,
    SONIDO_ZOMBIE2,
    SONIDO_MALEHIT1,
    SONIDO_MALEHIT2,
    SONIDO_MONHIT1,
    SONIDO_KAINHIT,
    SONIDO_KAINHIT2,
    SONIDO_KAINHIT3,
    SONIDO_KLAUGH,
    SONIDO_FTORCH1,
    SONIDO_TORCH1,
    SONIDO_TORCH2,
    SONIDO_SNOR05,
    SONIDO_GROWL1,
    SONIDO_GROWL2,
    SONIDO_HOWL05,
    SONIDO_SKEY2,
    SONIDO_TRUENO /* uno de los THNn.VAG (Sonido_CargaTrueno) */
};

#endif
