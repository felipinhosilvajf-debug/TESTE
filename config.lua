storeProducts = {
    food = {
        {'hamburguer', 250, 'Hamburguer', 'Comidas'},
        {'batatafrita', 250, 'Batata Frita', 'Comidas'},
        {'crepe', 250, 'Crepe', 'Comidas'},
        {'paodesal', 250, 'Pão de Sal', 'Comidas'},
        {'sushi', 250, 'Sushi', 'Comidas'},
        {'lasanha', 250, 'Lasanha', 'Comidas'},
        {'nestlechocolate', 250, 'Chocolate', 'Comidas'},
        {'tirascrocantes', 250, 'Tiras Crocantes', 'Comidas'},
        {'minifrangos', 250, 'Mini Frangos', 'Comidas'},
        {'hotdog', 250, 'Hot-Dog', 'Comidas'},
        {'heineken', 200, 'Heineken', 'Bebidas'},
        {'bebidacluck', 200, 'Bebida Cluck', 'Bebidas'},
        {'redbull', 200, 'RedBull', 'Bebidas'},
        {'cocacola', 200, 'Coca Cola', 'Bebidas'},
        {'jackdaniels', 200, 'Jack Daniels', 'Bebidas'},
        {'agua', 200, 'Água', 'Bebidas'},
        {'sprite', 200, 'Sprite', 'Bebidas'},
        {'whitepay', 200, 'White Pay', 'Bebidas'},
        {'cerveja', 200, 'Cerveja', 'Bebidas'},
        {'sucodelaranja', 200, 'Suco de Laranja', 'Bebidas'},
    },
    electronics = {
        {'radinho', 3000, 'Radinho', 'Eletrônicos'},
        {'celular', 5000, 'Celular', 'Eletrônicos'},
    },
    utilities = {
        {'gasolina', 1000, 'Gasolina', 'Utilitários'},
        {'kitdereparo', 10000, 'Kit de Reparo', 'Utilitários'},
    },
    illegal = {
        {'amonia', 250, 'Amonia', 'Insumos'},
        {'acidosulfurico', 250, 'Ácido Sulfurico', 'Insumos'},
        {'plastico', 300, 'Plastico', 'Insumos'},
        {'semente', 300, 'Semente', 'Insumos'},
        {'sabao', 400, 'Sabao', 'Insumos'},
        {'grampo', 400, 'Grampo', 'Insumos'},
        {'linha', 400, 'Linha', 'Insumos'},
        {'fibra', 400, 'Fibra', 'Insumos'},
        {'kitmedico50', 5000, 'Kit-Medico 50%', 'Cuidados'},
        {'vaso', 10000, 'Vaso', 'Equipamentos'},
        {'mesadedrogas', 30000, 'Mesa de Drogas', 'Equipamentos'},
    },
}



cfg = {
    key = 'B',
    groundBoxModel = 1220,
    groundBoxScale = 0.35,

    chestModel = 2977, -- Modelo do baú no chão (2977 = Baú de madeira clássico / 2332 = Cofre de metal)
    chestScale = 1.0,
    chestZOffset = -0.13, -- Ajuste no piso (Compensa o ponto pivô do modelo 2977 cujo fundo fica a +0.12m do pivô)

    maxWeight = {
        ['Pequena'] = 30;
        ['Média'] = 50;
        ['Grande'] = 80;
    };
    defaultImageSize = {128,128};

    slots = {
        ['Everyone'] = 20;
        ['Console'] = 30;
    },

    vehiclesSlots = 50;

    vipPersonalResources = {
        ['bpc_painelvip'] = true;
        ['bpc_patrocinador'] = true;
    };

    items = {
        ['hamburguer'] = {id=1, name='Hamburguer', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['batatafrita'] = {id=2, name='Batata Frita', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['crepe'] = {id=3, name='Crepe', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['paodesal'] = {id=4, name='Pao-de-sal', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['sushi'] = {id=5, name='Sushi', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['lasanha'] = {id=6, name='Lasanha', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['nestlechocolate'] = {id=7, name='Nestle-chocolate', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['tirascrocantes'] = {id=8, name='Tiras-crocantes', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['minifrangos'] = {id=9, name='Mini-Frangos', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['hotdog'] = {id=10, name='Hot-dog', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['heineken'] = {id=11, name='Heineken', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['bebidacluck'] = {id=12, name='Bebida-cluck', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['redbull'] = {id=13, name='Redbull', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['cocacola'] = {id=14, name='Coca-cola', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['jackdaniels'] = {id=15, name='Jack-daniels', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['agua'] = {id=16, name='Água', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['sprite'] = {id=17, name='Sprite', weight=0.25, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['whitepay'] = {id=18, name='White-pay', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['cerveja'] = {id=19, name='Cerveja', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['sucodelaranja'] = {id=20, name='Suco-de-laranja', weight=0.2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['portedearmas'] = {id=21, name='Porte de Armas', weight=0.20, maxUse=1, loseOnDie=false, tradable=false, usable=true, size={60,60}},
        ['rg'] = {id=22, name='RG', weight=0.20, maxUse=1, loseOnDie=false, tradable=false, usable=true, size={60,60}},
        ['cnh'] = {id=23, name='CNH', weight=0.20, maxUse=1, loseOnDie=false, tradable=false, usable=true, size={60,60}},

        ['kitmedico50'] = {id=24, name='Kit-medico-50%', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['kitmedico100'] = {id=25, name='Kit-medico-100%', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['jbl'] = {id=26, name='JBL', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['celular'] = {id=27, name='Celular', weight=0.20, maxUse=1, loseOnDie=false, tradable=true, usable=true, size={60,60}},
        ['radinho'] = {id=28, name='Radinho', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['gasolina'] = {id=30, name='Gasolina', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['municao12mm'] = {id=40, name='.12mm', weight=0.01, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['municao9mm'] = {id=41, name='.9mm', weight=0.01, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['municao556'] = {id=42, name='.556', weight=0.01, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['municao762'] = {id=43, name='.762', weight=0.01, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['municao50'] = {id=44, name='.50', weight=0.01, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['taser'] = {id=45, name='Taser', weight=0.6, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['m4'] = {id=46, name='M4', weight=5, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['mp5'] = {id=47, name='MP5', weight=3, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['ak47'] = {id=48, name='AK-47', weight=5, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['doze'] = {id=49, name='Doze', weight=5, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['glock'] = {id=50, name='Glock', weight=1, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['deagle'] = {id=51, name='Deagle', weight=1, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['tec9'] = {id=52, name='Tec-9', weight=3, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['sniper'] = {id=53, name='Sniper', weight=10, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['cacetete'] = {id=54, name='Cacetete', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['socoingles'] = {id=55, name='Soco-Ingles', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['faca'] = {id=56, name='Faca', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['paraquedas'] = {id=57, name='Paraquedas', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['kitdereparo'] = {id=65, name='Kit-de-reparo', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['nitro'] = {id=66, name='Nitro', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['dinheirosujo'] = {id=80, name='Dinheiro-Sujo', weight=0, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['mesadedrogas'] = {id=81, name='Mesa-de-Drogas', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['plastico'] = {id=82, name='Plastico', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['folhadaplanta'] = {id=83, name='Folha-da-Planta', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['semente'] = {id=87, name='Semente', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['maconhaembalada'] = {id=84, name='Maconha-Embalada', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['baseado'] = {id=88, name='Baseado', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['poquimico'] = {id=85, name='Po-Quimico', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['amonia'] = {id=90, name='Amonia', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['acidosulfurico'] = {id=89, name='Acido-Sulfurico', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['cocainaembalada'] = {id=86, name='Cocaina-Embalada', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['cocaina'] = {id=91, name='Cocaina', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        
        ['ticketcorrida'] = {id=100, name='Ticket-Corrida', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['funcionalpf'] = {id=120, name='Funcional-PF', weight=0.20, maxUse=1, loseOnDie=false, tradable=false, usable=true, size={60,60}},
        ['funcionalgcm'] = {id=121, name='Funcional-GCM', weight=0.20, maxUse=1, loseOnDie=false, tradable=false, usable=true, size={60,60}},
        ['funcionalpmesp'] = {id=122, name='Funcional-PMESP', weight=0.20, maxUse=1, loseOnDie=false, tradable=false, usable=true, size={60,60}},
        ['funcionalpcesp'] = {id=123, name='Funcional-PCESP', weight=0.20, maxUse=1, loseOnDie=false, tradable=false, usable=true, size={60,60}},
        ['funcionalbombeiro'] = {id=124, name='Funcional-Bombeiro', weight=0.20, maxUse=1, loseOnDie=false, tradable=false, usable=true, size={60,60}},
        ['carteiraoab'] = {id=125, name='Carteira-OAB', weight=0.20, maxUse=1, loseOnDie=false, tradable=false, usable=true, size={60,60}},

        ['sabao'] = {id=130, name='Sabao', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['grampo'] = {id=131, name='Grampo', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['chaveraspada'] = {id=132, name='Chave-Raspada', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['corpolockpick'] = {id=133, name='Corpo-Lockpick', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['lockpick'] = {id=31, name='Lockpick', weight=0.5, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['kevlar'] = {id=134, name='Kevlar', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['linha'] = {id=135, name='Linha', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['fibra'] = {id=136, name='Fibra', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['pano'] = {id=137, name='Pano', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['coletebalistico'] = {id=29, name='Colete balistico', weight=2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['caneta'] = {id=138, name='Caneta', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['bilhete'] = {id=139, name='Bilhete', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['vaso'] = {id=140, name='Vaso', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['regador'] = {id=141, name='Regador', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['correntinha'] = {id=150, name='Correntinha', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['cordaodeouro'] = {id=151, name='Cordão de Ouro', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['cordaoboss'] = {id=152, name='Cordão Boss', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['colardediamante'] = {id=153, name='Colar de Diamante', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['colardeouro'] = {id=154, name='Colar de Ouro', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['anel'] = {id=155, name='Anel', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['trofeu'] = {id=156, name='Troféu', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['diamante'] = {id=157, name='Diamante', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['carvao'] = {id=160, name='Carvao', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['prata'] = {id=161, name='Prata', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['ouro'] = {id=162, name='Ouro', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['rubi'] = {id=163, name='Rubi', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['esmeralda'] = {id=164, name='Esmeralda', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['diamanteminerio'] = {id=165, name='Diamante', weight=0.50, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['explosivo'] = {id=180, name='Explosivo', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['capsula'] = {id=181, name='Capsula', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['polvora'] = {id=182, name='Pólvora', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['projetil'] = {id=183, name='Projétil', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['pacote12mm'] = {id=190, name='Pacote 12mm', weight=2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['pacote9mm'] = {id=191, name='Pacote 9mm', weight=2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['pacote50'] = {id=192, name='Pacote .50', weight=2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['pacote556'] = {id=193, name='Pacote .556', weight=2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['pacote762'] = {id=194, name='Pacote .762', weight=2, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['explosivoplastico'] = {id=195, name='Explosivo Plástico', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=false, size={60,60}},
        ['detonador'] = {id=196, name='Detonador', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=false, size={60,60}},
        ['temporizador'] = {id=197, name='Temporizador', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=false, size={60,60}},
        ['kiteletrico'] = {id=198, name='Kit Elétrico', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=false, size={60,60}},
        ['explosivoc4'] = {id=199, name='Explosivo C4', weight=3, maxUse=1, loseOnDie=true, tradable=true, usable=false, size={60,60}},

        ['skate'] = {id=200, name='Skate', weight=2.0, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['algema'] = {id=201, name='Algema', weight=0.5, maxUse=1, loseOnDie=true, tradable=true, usable=false, size={60,60}},
        ['corda'] = {id=202, name='Corda', weight=0.5, maxUse=1, loseOnDie=true, tradable=true, usable=false, size={60,60}},

        ['algodao'] = {id=203, name='Algodão', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=false, size={60,60}},
        ['acodecarbono'] = {id=204, name='Aço de Carbono', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=false, size={60,60}},
        ['elosdecorrente'] = {id=205, name='Elos de Corrente', weight=0.20, maxUse=1, loseOnDie=true, tradable=true, usable=false, size={60,60}},

        ['mochilamedia'] = {id=220, name='Mochila Média', weight=1, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},
        ['mochilagrande'] = {id=221, name='Mochila Grande', weight=1, maxUse=1, loseOnDie=true, tradable=true, usable=true, size={60,60}},

        ['mochilahalloween'] = {id=400, name='Mochila Halloween', maxUse=1, weight=1, loseOnDie=false, tradable=true, usable=true, size={60,60}, clothe={
            type = 'Mochilas',
            male = {texture='sailor_hand_1', model=65};
            female = {texture='sailor_f_tshirt_2', model=20};
        }},
        ['bermudahalloween'] = {id=401, name='Bermuda Halloween', maxUse=1, weight=1, loseOnDie=false, tradable=true, usable=true, size={60,60}, clothe={
            type = 'Shorts',
            male = {texture='sailor_m_legs_2', model=110};
            female = {texture='sailor_f_tshirt_2', model=20};
        }},
        ['blusahalloween'] = {id=402, name='Blusa Halloween', maxUse=1, weight=1, loseOnDie=false, tradable=true, usable=true, size={60,60}, clothe={
            type = 'Blusas',
            male = {texture='sailor_m_tshirt_2', model=210};
            female = {texture='sailor_f_tshirt_2', model=20};
        }},
    },

    storeMaxQuantity = 1000,

    stores = {
        {
            pos = {-610.581, -537.095, 25.523},
            title = 'Loja de Comidas',
            type = 'food',
            interior = 0,
            dimension = 0,
            blip = 10,
            filters = {'Todos', 'Comidas', 'Bebidas'},
            items = storeProducts.food,
        },
        {
            pos = {2488.26880, -1666.32947, 13.34375},
            title = 'Loja de Comidas',
            type = 'food',
            interior = 0,
            dimension = 0,
            blip = 10,
            filters = {'Todos', 'Comidas', 'Bebidas'},
            items = storeProducts.food,
        },
        {
            pos = {-1675.864, 431.872, 7.18},
            title = 'Loja de Comidas',
            type = 'food',
            interior = 0,
            dimension = 0,
            blip = 10,
            filters = {'Todos', 'Comidas', 'Bebidas'},
            items = storeProducts.food,
        },
        {
            pos = {1308.069, -893.102, 39.588},
            title = 'Loja de Comidas',
            type = 'food',
            interior = 0,
            dimension = 0,
            blip = 10,
            filters = {'Todos', 'Comidas', 'Bebidas'},
            items = storeProducts.food,
        },
        {
            pos = {1045.691, -1010.262, 32.25},
            title = 'Loja de Comidas',
            type = 'food',
            interior = 0,
            dimension = 0,
            blip = 10,
            filters = {'Todos', 'Comidas', 'Bebidas'},
            items = storeProducts.food,
        },
        {
            pos = {-2672.273, 258.592, 4.633},
            title = 'Loja de Comidas',
            type = 'food',
            interior = 0,
            dimension = 0,
            blip = 10,
            filters = {'Todos', 'Comidas', 'Bebidas'},
            items = storeProducts.food,
        },
        {
            pos = {-2336.462, -166.804, 35.555},
            title = 'Loja de Comidas',
            type = 'food',
            interior = 0,
            dimension = 0,
            blip = 10,
            filters = {'Todos', 'Comidas', 'Bebidas'},
            items = storeProducts.food,
        },
        {
            pos = {2472.52, 2034.207, 11.062},
            title = 'Loja de Comidas',
            type = 'food',
            interior = 0,
            dimension = 0,
            blip = 10,
            filters = {'Todos', 'Comidas', 'Bebidas'},
            items = storeProducts.food,
        },
        {
            pos = {928.608, -1352.943, 13.344},
            title = 'Loja de Comidas',
            type = 'food',
            interior = 0,
            dimension = 0,
            blip = 10,
            filters = {'Todos', 'Comidas', 'Bebidas'},
            items = storeProducts.food,
        },
        {
            pos = {-78.724, -1169.772, 2.145},
            title = 'Loja de Comidas',
            type = 'food',
            interior = 0,
            dimension = 0,
            blip = 10,
            filters = {'Todos', 'Comidas', 'Bebidas'},
            items = storeProducts.food,
        },
        {
            pos = {1390.484, -1178.047, 25.992},
            title = 'Loja de Comidas',
            type = 'food',
            interior = 0,
            dimension = 0,
            blip = 10,
            filters = {'Todos', 'Comidas', 'Bebidas'},
            items = storeProducts.food,
        },
        {
            pos = {1440.053, -779.026, 90.008},
            title = 'Loja de Comidas',
            type = 'food',
            interior = 0,
            dimension = 0,
            blip = 10,
            filters = {'Todos', 'Comidas', 'Bebidas'},
            items = storeProducts.food,
        },
        {
            pos = {1245.026, -1483.459, 14.062},
            title = 'Loja de Comidas',
            type = 'food',
            interior = 0,
            dimension = 0,
            blip = 10,
            filters = {'Todos', 'Comidas', 'Bebidas'},
            items = storeProducts.food,
        },
        {
            pos = {2471.90967, -1674.78113, 13.33527},
            title = 'Loja de Eletrônicos',
            type = 'utils',
            interior = 0,
            dimension = 0,
            blip = 12,
            filters = {'Todos', 'Eletrônicos'},
            items = storeProducts.electronics,
        },
        {
            pos = {2085.665, 2054.952, 11.058},
            title = 'Loja de Eletrônicos',
            type = 'utils',
            interior = 0,
            dimension = 0,
            blip = 12,
            filters = {'Todos', 'Eletrônicos'},
            items = storeProducts.electronics,
        },
        {
            pos = {2546.502, 1972.266, 10.82},
            title = 'Loja de Eletrônicos',
            type = 'utils',
            interior = 0,
            dimension = 0,
            blip = 12,
            filters = {'Todos', 'Eletrônicos'},
            items = storeProducts.electronics,
        },
        {
            pos = {-1582.189, 947.958, 7.188},
            title = 'Loja de Eletrônicos',
            type = 'utils',
            interior = 0,
            dimension = 0,
            blip = 12,
            filters = {'Todos', 'Eletrônicos'},
            items = storeProducts.electronics,
        },
        {
            pos = {1980.164, -1283.051, 23.969},
            title = 'Loja de Eletrônicos',
            type = 'utils',
            interior = 0,
            dimension = 0,
            blip = 12,
            filters = {'Todos', 'Eletrônicos'},
            items = storeProducts.electronics,
        },
        {
            pos = {1228.467, 311.503, 19.758},
            title = 'Loja de Ilegais',
            type = 'illegal',
            interior = 0,
            dimension = 0,
            blip = 23,
            filters = {'Todos', 'Insumos', 'Equipamentos', 'Cuidados'},
            items = storeProducts.illegal,
        },
        {
            pos = {1073.194, -345.358, 73.992},
            title = 'Loja de Ilegais',
            type = 'illegal',
            interior = 0,
            dimension = 0,
            blip = 23,
            filters = {'Todos', 'Insumos', 'Equipamentos', 'Cuidados'},
            items = storeProducts.illegal,
        },
        {
            pos = {2122.718, 925.603, 10.82},
            title = 'Loja de Utilitários',
            type = 'utils',
            interior = 0,
            dimension = 0,
            blip = 12,
            filters = {'Todos', 'Utilitários'},
            items = storeProducts.utilities,
        },
        {
            pos = {2196.868, 2466.898, 10.82},
            title = 'Loja de Utilitários',
            type = 'utils',
            interior = 0,
            dimension = 0,
            blip = 12,
            filters = {'Todos', 'Utilitários'},
            items = storeProducts.utilities,
        },
        {
            pos = {1941.622, -1782.18, 13.391},
            title = 'Loja de Utilitários',
            type = 'utils',
            interior = 0,
            dimension = 0,
            blip = 12,
            filters = {'Todos', 'Utilitários'},
            items = storeProducts.utilities,
        },
        {
            pos = {1013.204, -935.525, 42.18},
            title = 'Loja de Utilitários',
            type = 'utils',
            interior = 0,
            dimension = 0,
            blip = 12,
            filters = {'Todos', 'Utilitários'},
            items = storeProducts.utilities,
        },
        {
            pos = {-1687.666, 407.913, 7.18},
            title = 'Loja de Utilitários',
            type = 'utils',
            interior = 0,
            dimension = 0,
            blip = 12,
            filters = {'Todos', 'Utilitários'},
            items = storeProducts.utilities,
        },
        {
            pos = {875.918, -1564.988, 13.533},
            title = 'Loja de Utilitários',
            type = 'utils',
            interior = 0,
            dimension = 0,
            blip = 12,
            filters = {'Todos', 'Utilitários'},
            items = storeProducts.utilities,
        },
    },

    clothes = {
        male = {
            ['Bonés'] = {
                {'sailor_head_1', 23};
                {'sailor_head_2', 27};
                {'sailor_head_3', 52};
                {'sailor_head_4', 52};
                {'sailor_head_5', 53};
            },
            ['Relógios'] = {
                {'sailor_lwrist_1', 4};
                {'sailor_lwrist_2', 7};
            },
            ['Máscaras'] = {
                {'sailor_beard_1', 47};
            },
            ['Mochilas'] = {
                {'sailor_hand_1', 64};
                {'sailor_hand_2', 6};
            },
            ['Óculos'] = {
                {'sailor_eyes_1', 10};
                {'sailor_eyes_2', 16};
                {'sailor_eyes_3', 20};
            },
            ['Coletes'] = {
                {'sailor_m_vest_1', 6}
            },
            ['Sapatos'] = {
                {'sailor_m_feet_1', 21};
                {'sailor_m_feet_2', 65};
                {'sailor_m_feet_3', 18};
                {'sailor_m_feet_4', 58};
                {'sailor_m_feet_5', 25};
                {'sailor_m_feet_6', 43};
                {'sailor_m_feet_7', 30};
                {'sailor_m_feet_8', 3};
            },
            ['Calças'] = {
                {'sailor_m_legs_2', 109};
                {'sailor_m_legs_3', 28};
                {'sailor_m_legs_4', 16};
                {'sailor_m_legs_5', 36};
                {'sailor_m_legs_6', 43};
            },
            ['Blusas'] = {
                {'sailor_m_tshirt_1', 27};
                {'sailor_m_tshirt_2', 209};
                {'sailor_m_tshirt_3', 30};
                {'sailor_m_tshirt_5', 50};
                {'sailor_m_tshirt_6', 102};
                {'sailor_m_tshirt_7', 17};
                {'sailor_m_tshirt_4', 114};
            },
            ['Correntes'] = {
                {'sailor_teef_1', 20};
            }
        },
        female = {
            ['Bonés'] = {
                {'sailor_head_1', 23};
                {'sailor_head_2', 27};
                {'sailor_head_3', 52};
                {'sailor_head_4', 52};
                {'sailor_head_5', 53};
            },
            ['Máscaras'] = {
                {'sailor_beard_1', 47};
            },
            ['Óculos'] = {
                {'sailor_eyes_2', 16};
                {'sailor_eyes_3', 20};
            },
            ['Sapatos'] = {
                {'sailor_f_feet_1', 16};
                {'sailor_f_feet_2', 53};
                {'sailor_f_feet_3', 18};
                {'sailor_f_feet_4', 58};
                {'sailor_f_feet_5', 25};
                {'sailor_f_feet_6', 9};
            },
            ['Calças'] = {
                {'sailor_f_legs_2', 20};
                {'sailor_f_legs_4', 10};
                {'sailor_f_legs_5', 28};
                {'sailor_f_legs_6', 33};
                {'sailor_f_legs_7', 34};
                {'sailor_f_legs_8', 8};
            },
            ['Blusas'] = {
                {'sailor_f_tshirt_2', 3};
                {'sailor_f_tshirt_3', 193};
                {'sailor_f_tshirt_4', 27};
                {'sailor_f_tshirt_5', 193};
                {'sailor_f_tshirt_7', 47};
                {'sailor_f_tshirt_8', 42};
                {'sailor_f_tshirt_6', 109};
            },
            ['Coletes'] = {
                {'sailor_f_vest_1', 6};
            },
            ['Mochilas'] = {
                {'sailor_hand_1', 64};
            },
            ['Relógios'] = {
                {'sailor_lwrist_1', 4};
            },
            ['Piercings'] = {
				{'sailor_teef_1', 10};
				{'sailor_teef_2', 10};
				{'sailor_teef_3', 10};
			},
            ['Correntes'] = {
                {'sailor_teef_1', 20};
            }
        }
    }
}

local inventoryNamesById = {}
for name, item in pairs(cfg.items) do
    -- A imagem usa a chave interna, por exemplo mochilahalloween.png.
    item.image = name..'.png'
    if item.id then
        assert(not inventoryNamesById[item.id], 'ID duplicado no inventário: '..tostring(item.id))
        inventoryNamesById[item.id] = name
    end
end

function getInventoryItemName(item)
    if type(item) == 'string' and cfg.items[item] then return item end
    if type(item) ~= 'number' and type(item) ~= 'string' then return false end
    local id = tonumber(item)
    if not id or id ~= id or id == math.huge or id == -math.huge or id % 1 ~= 0 then return false end
    return inventoryNamesById[id] or false
end

function getInventoryItemId(item)
    local name = getInventoryItemName(item)
    return name and cfg.items[name].id or false
end

function getInventoryClothingCategory(clotheDef, gender)
    if not clotheDef then return false end
    if type(clotheDef) == "string" then return clotheDef end
    local cType = clotheDef.type
    if cType == "Shorts" then
        return "Calças"
    end
    return cType or false
end

function getInventoryWornClothe(gender, category, appearance)
    if not appearance or type(appearance.clothes) ~= "table" then
        return false
    end
    local clothesTable = appearance.clothes
    local g = gender or "male"
    local catList = cfg.clothes and cfg.clothes[g] and cfg.clothes[g][category]
    if catList then
        for _, def in ipairs(catList) do
            local tex = def[1] or def.texture
            if tex and clothesTable[tex] then
                return true, tex, clothesTable[tex]
            end
        end
    end
    for itemName, conf in pairs(cfg.items) do
        if conf.clothe then
            local cType = conf.clothe.type
            if cType == "Shorts" then cType = "Calças" end
            if cType == category then
                local spec = conf.clothe[g] or conf.clothe.male or conf.clothe.female or conf.clothe
                if spec and spec.texture and clothesTable[spec.texture] then
                    return true, spec.texture, clothesTable[spec.texture], itemName
                end
            end
        end
    end
    return false
end
