#if defined _mapas_eb_included
    #endinput
#endif
#define _mapas_eb_included

new portaoeb1, portaoeb2;
forward FecharPortaoeb(idportao);
new portaopcc;

stock mapas1()
{
    // MAPA DA HQ
    new hq_exercito;
	hq_exercito = CreateDynamicObject(19353, 1367.258911, -1880.686645, 14.274226, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1373.623168, -1881.456787, 14.274226, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1379.900024, -1882.485107, 14.282234, 0.000000, -1.699998, -106.499977, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1367.271362, -1880.583862, 17.772680, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1370.478149, -1880.971557, 17.772680, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1373.665283, -1881.357177, 17.772680, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1376.772460, -1881.732788, 17.772680, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1379.895507, -1882.201293, 17.765626, 0.000000, -1.699998, -98.600074, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1383.052001, -1882.459960, 17.759096, 0.000000, -1.699998, -90.600067, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1386.241577, -1882.493164, 17.759096, 0.000000, -1.699998, -90.600067, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1389.451049, -1882.526733, 17.759096, 0.000000, -1.699998, -90.600067, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1392.640869, -1882.560302, 17.759096, 0.000000, -1.699998, -90.600067, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1395.570556, -1883.346923, 17.781938, 0.000000, -1.699998, -119.400054, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1398.367553, -1884.922729, 17.781938, 0.000000, -1.699998, -119.400054, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1397.766113, -1886.262207, 17.790809, 0.000000, -1.699998, -179.500305, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1397.794067, -1889.481567, 17.790809, 0.000000, -1.699998, -179.500305, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19388, 1396.019165, -1892.169189, 17.792390, 0.000000, 0.000000, 89.199935, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1397.855468, -1890.662231, 17.792682, 0.000000, -0.099999, 169.299575, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1392.809936, -1892.138305, 17.796352, 0.000000, -0.099999, 89.399551, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1389.599975, -1892.104858, 17.796352, 0.000000, -0.099999, 89.399551, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1386.390502, -1892.071533, 17.796352, 0.000000, -0.099999, 89.399551, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1383.180664, -1892.037963, 17.796352, 0.000000, -0.099999, 89.399551, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1380.826782, -1890.684570, 17.797870, 0.000000, -0.099999, 31.099582, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1380.030639, -1887.744384, 17.799406, 0.000000, -0.099999, -0.300419, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1380.047485, -1884.544311, 17.799406, 0.000000, -0.099999, -0.300419, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1381.547485, -1882.800292, 17.797866, 0.000000, -0.099999, -82.100379, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1367.078002, -1882.180664, 19.580085, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1366.657714, -1885.655517, 19.543443, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1366.236694, -1889.130859, 19.506792, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1365.819091, -1892.585571, 19.470352, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1365.398925, -1896.050659, 19.433797, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1364.979492, -1899.515625, 19.397258, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1370.264770, -1882.565551, 19.580085, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1369.844360, -1886.040161, 19.543439, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1369.425292, -1889.504638, 19.506893, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1369.005126, -1892.979492, 19.470249, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1368.584350, -1896.454345, 19.433605, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1368.165405, -1899.909057, 19.397161, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1373.432128, -1882.948486, 19.580085, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1373.012695, -1886.413085, 19.543544, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1372.593505, -1889.878051, 19.507005, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1372.174072, -1893.343017, 19.470464, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1371.753906, -1896.817138, 19.433818, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1371.333129, -1900.291748, 19.397165, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1376.609130, -1883.332885, 19.580085, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1376.190429, -1886.797607, 19.543542, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1375.771362, -1890.262329, 19.507001, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1375.350830, -1893.736938, 19.470357, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1374.931030, -1897.200805, 19.433811, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1374.512817, -1900.656005, 19.397375, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1379.795776, -1883.719116, 19.580085, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1379.375122, -1887.193725, 19.543436, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1378.954589, -1890.668334, 19.506792, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1378.534179, -1894.143188, 19.470148, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1378.115234, -1897.608276, 19.433609, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1377.699829, -1901.043212, 19.397382, 0.000000, 90.599967, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1382.782714, -1884.052246, 19.580610, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1382.556274, -1887.406616, 19.545227, 0.000000, 90.599967, -97.900077, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1382.080566, -1890.833496, 19.508995, 0.000000, 90.599967, -97.900077, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1381.600341, -1894.290405, 19.472454, 0.000000, 90.599967, -97.900077, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1381.123291, -1897.727539, 19.436124, 0.000000, 90.599967, -97.900077, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1380.643676, -1901.184326, 19.399583, 0.000000, 90.599967, -97.900077, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1385.982421, -1884.101928, 19.580610, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1389.181274, -1884.152221, 19.580610, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1392.390747, -1884.203002, 19.580610, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1395.600097, -1884.253295, 19.580610, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1398.809448, -1884.303955, 19.580610, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1384.545288, -1887.591308, 19.543872, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1384.489624, -1891.110229, 19.507020, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1384.434692, -1894.598388, 19.470495, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1384.169555, -1898.074340, 19.434059, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1383.626586, -1901.406127, 19.399078, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1386.825561, -1901.456909, 19.399078, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1390.014892, -1901.507324, 19.399078, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1393.224853, -1901.557739, 19.399078, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.433715, -1901.608398, 19.399078, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1386.880737, -1897.988159, 19.435407, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1390.089843, -1898.038818, 19.435407, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1393.279663, -1898.088989, 19.435407, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.489135, -1898.139526, 19.435407, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1386.935180, -1894.538940, 19.471525, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1390.134399, -1894.589477, 19.471525, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1393.343750, -1894.640014, 19.471525, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.552856, -1894.690551, 19.471525, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1387.698974, -1891.161010, 19.507020, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1390.908691, -1891.211181, 19.507020, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1394.108154, -1891.261352, 19.507020, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1397.317993, -1891.312011, 19.507020, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1387.754150, -1887.641235, 19.543888, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1390.973632, -1887.691650, 19.543888, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1394.152954, -1887.742065, 19.543888, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1397.342163, -1887.791992, 19.543888, 0.000000, 90.599967, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1367.255615, -1901.517700, 17.539218, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1367.243530, -1901.618408, 14.120720, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1370.422607, -1901.900512, 17.539218, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1370.410400, -1902.001098, 14.120722, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1373.584716, -1902.177246, 14.114494, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1376.774536, -1902.143920, 14.114494, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1379.974487, -1902.110229, 14.114494, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1383.184570, -1902.076782, 14.114494, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1386.374145, -1902.043457, 14.114494, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1389.573974, -1902.009887, 14.114494, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1392.773803, -1901.976440, 14.114494, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1395.983886, -1901.942504, 14.114494, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1373.583618, -1902.074584, 17.572969, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1376.783447, -1902.041381, 17.572969, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1379.992919, -1902.008178, 17.572969, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1383.192504, -1901.974853, 17.572969, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1386.391967, -1901.941650, 17.572969, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1389.591552, -1901.908447, 17.572969, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1392.801147, -1901.875122, 17.572969, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1395.980834, -1901.842285, 17.572969, 0.000000, -1.699998, -89.399925, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1397.531372, -1893.479614, 17.657463, 0.000000, -0.299998, -179.799957, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1397.512939, -1893.479614, 14.157510, 0.000000, -0.299998, -179.799957, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1397.524536, -1896.679321, 14.157510, 0.000000, -0.299998, -179.799957, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1397.542114, -1896.679321, 17.647464, 0.000000, -0.299998, -179.799957, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1397.552734, -1899.880371, 17.647464, 0.000000, -0.299998, -179.799957, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1397.534057, -1899.880371, 14.157510, 0.000000, -0.299998, -179.799957, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1397.537963, -1901.070678, 14.157510, 0.000000, -0.299998, -179.799957, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1397.556274, -1901.070678, 17.637466, 0.000000, -0.299998, -179.799957, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.315551, -1894.001586, 16.415189, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.368041, -1890.661987, 16.386039, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.392944, -1889.031616, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.442504, -1885.862426, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1393.106079, -1893.911987, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1393.160644, -1890.412475, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1393.214843, -1886.972900, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1393.294921, -1884.433837, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1390.125244, -1884.384033, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1386.956054, -1884.333740, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1383.776733, -1884.283569, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1380.637695, -1884.234497, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1380.583251, -1887.693725, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1383.732299, -1887.742919, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1386.921630, -1887.793334, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1390.030883, -1887.842041, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1389.988891, -1890.532226, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1386.820190, -1890.482055, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1383.640747, -1890.431884, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1380.541137, -1890.383544, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1389.906982, -1893.861572, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1386.707397, -1893.811401, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1383.527709, -1893.761108, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1380.487792, -1893.713256, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.310424, -1894.314331, 16.187900, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.301391, -1894.896850, 15.952977, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.294799, -1895.329711, 15.666745, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.289306, -1895.692749, 15.369908, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.283569, -1896.064941, 15.103145, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.276245, -1896.517822, 14.837092, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.271118, -1896.850952, 14.509992, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.260742, -1897.504272, 14.185686, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.252075, -1898.058349, 13.780510, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.243408, -1898.612182, 13.345327, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.236572, -1899.035156, 13.009004, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.227783, -1899.567626, 12.693635, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1396.217529, -1900.249755, 12.469582, 0.000000, 89.499923, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(1422, 1367.724487, -1876.388061, 12.862811, 0.000000, 0.000000, -9.199998, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(1422, 1379.644165, -1877.966430, 12.862811, 0.000000, 0.000000, 1.399994, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(1466, 1381.273803, -1881.393676, 13.502808, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 1, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 2, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(1466, 1384.144042, -1881.393676, 13.502808, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 1, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 2, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(1466, 1387.064453, -1881.393676, 13.502808, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 1, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 2, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(1466, 1389.973999, -1881.393676, 13.502808, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 1, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 2, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(1466, 1392.973876, -1881.393676, 13.502808, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 1, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 2, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(1466, 1396.103881, -1881.393676, 13.502808, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 1, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 2, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(1466, 1396.103881, -1881.393676, 15.812808, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 1, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 2, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(1466, 1392.973876, -1881.393676, 15.812808, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 1, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 2, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(1466, 1389.973754, -1881.393676, 15.812808, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 1, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 2, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(1466, 1387.063842, -1881.393676, 15.812808, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 1, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 2, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(1466, 1384.143676, -1881.393676, 15.812808, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 1, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 2, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(1466, 1381.273437, -1881.393676, 15.812808, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 1, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 2, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1393.294921, -1884.433837, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(2659, 1364.560791, -1880.016845, 12.652810, 0.000000, 0.000000, -22.099992, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(hq_exercito, 0, "{00FF00}VIRTUALBOOST.ONLINE", 70, "Arial", 25, 1, 0xFFFFFFFF, 0x00000000, 0);
	hq_exercito = CreateDynamicObject(3279, 1389.238891, -1887.607299, 19.622806, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 1, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterial(hq_exercito, 2, 18901, "matclothes", "bandanacamo", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1395.979492, -1884.784545, 16.398813, 0.000000, 89.999969, -90.900062, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1376.521484, -1881.569946, 17.798797, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterialText(hq_exercito, 0, "{00FF00}BASE OPERACIONAL", 90, "Arial", 25, 1, 0xFFFFFFFF, 0x00000000, 1);
	hq_exercito = CreateDynamicObject(2659, 1377.415405, -1881.676513, 17.942811, 0.000000, 0.000000, -5.999992, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(2659, 1377.415405, -1881.676513, 17.592821, 0.000000, 0.000000, -5.999992, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(2659, 1375.825195, -1881.508544, 17.942815, 0.000000, 0.000000, -5.999992, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(2659, 1375.825195, -1881.508544, 17.592805, 0.000000, 0.000000, -5.999992, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(19353, 1370.546264, -1880.918579, 17.770896, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	SetDynamicObjectMaterialText(hq_exercito, 0, "{00FF00}EXERCITO BRASILEIRO", 90, "Arial", 25, 1, 0xFFFFFFFF, 0x00000000, 1);
	hq_exercito = CreateDynamicObject(2659, 1371.328247, -1880.965698, 17.622806, 0.000000, 0.000000, -6.999991, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(2659, 1371.328247, -1880.965698, 17.902812, 0.000000, 0.000000, -6.999991, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(2659, 1369.819091, -1880.780151, 17.622806, 0.000000, 0.000000, -6.999991, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	hq_exercito = CreateDynamicObject(2659, 1369.819091, -1880.780151, 17.902809, 0.000000, 0.000000, -6.999991, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_exercito, 0, 18996, "mattextures", "sampblack", 0x00000000);
	////////////////////////////////////////MURETINHA DA BASE PRINCIPAL////////////////////////////////////////////////////
	new eb_mureta;
	eb_mureta = CreateDynamicObject(19377, 2625.791015, -2334.967285, 17.838682, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(eb_mureta, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	eb_mureta = CreateDynamicObject(19377, 2625.791015, -2344.568603, 17.838678, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(eb_mureta, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	eb_mureta = CreateDynamicObject(19377, 2625.791015, -2354.188720, 17.108667, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(eb_mureta, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	eb_mureta = CreateDynamicObject(19377, 2630.522216, -2330.246337, 17.848672, 0.000000, 0.000000, -90.000015, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(eb_mureta, 0, 18901, "matclothes", "bandanacamo", 0x00000000);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	hq_exercito = CreateDynamicObject(656, 1397.949584, -1877.918212, 9.292804, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	hq_exercito = CreateDynamicObject(656, 1361.738769, -1874.828247, 9.292804, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	
		//Loja acessorios////////////////////////////////////////////////////////////////////////////////////////////////////////
	new loja_acessorios;
	loja_acessorios = CreateDynamicObject(19377, 1078.925537, -1727.050903, 12.692192, 0.000000, 90.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 19787, "samplcdtvs1", "samplcdtv1screen", 0x00000000);
	loja_acessorios = CreateDynamicObject(19377, 1078.925537, -1727.050903, 16.492200, 0.000000, 90.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 19787, "samplcdtvs1", "samplcdtv1screen", 0x00000000);
	loja_acessorios = CreateDynamicObject(19377, 1073.775390, -1727.050903, 11.162191, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 18646, "matcolours", "blue", 0x00000000);
	loja_acessorios = CreateDynamicObject(19377, 1084.065673, -1727.050903, 11.162191, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 18646, "matcolours", "blue", 0x00000000);
	loja_acessorios = CreateDynamicObject(19377, 1078.925537, -1722.320190, 11.732192, 90.000000, 0.000000, 90.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 19787, "samplcdtvs1", "samplcdtv1screen", 0x00000000);
	loja_acessorios = CreateDynamicObject(2659, 1073.929199, -1730.678344, 15.431420, 0.000000, 0.000000, 89.500030, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(loja_acessorios, 0, "LOJA ACESSORIOS", 70, "Arial", 25, 1, 0xFFFFFFFF, 0x00000000, 0);
	loja_acessorios = CreateDynamicObject(2659, 1073.934936, -1730.058105, 15.011421, 0.000000, 0.000000, 89.500030, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(loja_acessorios, 0, "VIRTUAL BOOST", 70, "Arial", 25, 1, 0xFFFFFFFF, 0x00000000, 0);
	loja_acessorios = CreateDynamicObject(1432, 1082.475952, -1730.477050, 12.874533, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 19063, "xmasorbs", "foil3-128x128", 0x00000000);
	SetDynamicObjectMaterial(loja_acessorios, 2, 19853, "mihouse1", "yellowwall1", 0x00000000);
	loja_acessorios = CreateDynamicObject(2399, 1074.058837, -1730.793823, 13.595922, 0.000000, 0.000000, 88.700019, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 19853, "mihouse1", "yellowwall1", 0x00000000);
	SetDynamicObjectMaterial(loja_acessorios, 1, 19853, "mihouse1", "yellowwall1", 0x00000000);
	SetDynamicObjectMaterial(loja_acessorios, 2, 19853, "mihouse1", "yellowwall1", 0x00000000);
	loja_acessorios = CreateDynamicObject(2399, 1074.080810, -1729.834106, 13.595922, 0.000000, 0.000000, 88.700019, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 14668, "711c", "bwtilebroth", 0x00000000);
	SetDynamicObjectMaterial(loja_acessorios, 1, 19853, "mihouse1", "yellowwall1", 0x00000000);
	SetDynamicObjectMaterial(loja_acessorios, 2, 19853, "mihouse1", "yellowwall1", 0x00000000);
	loja_acessorios = CreateDynamicObject(2399, 1074.101440, -1728.934204, 13.595922, 0.000000, 0.000000, 88.700019, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 14668, "711c", "CJ_7_11_TILE", 0x00000000);
	SetDynamicObjectMaterial(loja_acessorios, 1, 19853, "mihouse1", "yellowwall1", 0x00000000);
	SetDynamicObjectMaterial(loja_acessorios, 2, 19853, "mihouse1", "yellowwall1", 0x00000000);
	loja_acessorios = CreateDynamicObject(2399, 1074.119262, -1728.164184, 13.595922, 0.000000, 0.000000, 88.700019, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 9514, "711_sfw", "supasave_sfw", 0x00000000);
	SetDynamicObjectMaterial(loja_acessorios, 1, 19853, "mihouse1", "yellowwall1", 0x00000000);
	SetDynamicObjectMaterial(loja_acessorios, 2, 19853, "mihouse1", "yellowwall1", 0x00000000);
	loja_acessorios = CreateDynamicObject(994, 1077.868652, -1731.787963, 12.849699, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 18646, "matcolours", "blue", 0x00000000);
	loja_acessorios = CreateDynamicObject(2390, 1078.207519, -1722.651611, 13.708129, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 19063, "xmasorbs", "foil3-128x128", 0x00000000);
	loja_acessorios = CreateDynamicObject(2390, 1079.108154, -1722.651611, 13.708129, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 19058, "xmasboxes", "wrappingpaper16", 0x00000000);
	loja_acessorios = CreateDynamicObject(2390, 1079.948364, -1722.651611, 13.708129, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 19058, "xmasboxes", "wrappingpaper16", 0x00000000);
	loja_acessorios = CreateDynamicObject(2390, 1079.948364, -1722.651611, 13.708129, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(loja_acessorios, 0, 19058, "xmasboxes", "wrappingpaper28", 0x00000000);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	loja_acessorios = CreateDynamicObject(1703, 1074.498657, -1726.404052, 12.786416, 0.000000, 0.000000, 87.899986, -1, -1, -1, 300.00, 300.00); 
	loja_acessorios = CreateDynamicObject(1815, 1075.513183, -1726.017700, 12.778129, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	loja_acessorios = CreateDynamicObject(2458, 1083.146728, -1725.085571, 12.784003, 0.000000, 0.000000, 88.400001, -1, -1, -1, 300.00, 300.00); 
	loja_acessorios = CreateDynamicObject(2410, 1079.660278, -1722.438842, 15.149533, 82.299972, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	loja_acessorios = CreateDynamicObject(2390, 1077.147094, -1722.651611, 13.708129, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	
	new hq_pcc;
	hq_pcc = CreateDynamicObject(19377, 1328.542358, -915.294921, 39.949813, 0.000000, 0.000000, 78.600013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_pcc, 0, 18646, "matcolours", "grey-80-percent", 0x00000000);
	hq_pcc = CreateDynamicObject(19377, 1319.181396, -913.407409, 39.949813, 0.000000, 0.000000, 78.600013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_pcc, 0, 18646, "matcolours", "grey-80-percent", 0x00000000);
	hq_pcc = CreateDynamicObject(19377, 1309.731201, -911.501770, 39.949813, 0.000000, 0.000000, 78.600013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_pcc, 0, 18646, "matcolours", "grey-80-percent", 0x00000000);
	hq_pcc = CreateDynamicObject(19377, 1304.756469, -905.802673, 39.829830, 0.000000, 0.000000, 2.600031, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_pcc, 0, 18646, "matcolours", "grey-80-percent", 0x00000000);
	hq_pcc = CreateDynamicObject(19377, 1304.319458, -896.172912, 39.829830, 0.000000, 0.000000, 2.600031, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_pcc, 0, 18646, "matcolours", "grey-80-percent", 0x00000000);
	hq_pcc = CreateDynamicObject(19377, 1342.422851, -913.220520, 39.949813, 0.000000, 0.000000, 2.099999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_pcc, 0, 18646, "matcolours", "grey-80-percent", 0x00000000);
	hq_pcc = CreateDynamicObject(19377, 1342.070556, -903.607055, 39.949813, 0.000000, 0.000000, 2.099999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_pcc, 0, 18646, "matcolours", "grey-80-percent", 0x00000000);
	hq_pcc = CreateDynamicObject(19377, 1341.718261, -893.993591, 39.949813, 0.000000, 0.000000, 2.099999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_pcc, 0, 18646, "matcolours", "grey-80-percent", 0x00000000);
	hq_pcc = CreateDynamicObject(19377, 1341.366333, -884.390197, 39.949813, 0.000000, 0.000000, 2.099999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_pcc, 0, 18646, "matcolours", "grey-80-percent", 0x00000000);
	hq_pcc = CreateDynamicObject(19377, 1341.014770, -874.796936, 39.949813, 0.000000, 0.000000, 2.099999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_pcc, 0, 18646, "matcolours", "grey-80-percent", 0x00000000);
	hq_pcc = CreateDynamicObject(19377, 1340.662109, -865.173645, 39.949813, 0.000000, 0.000000, 2.099999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_pcc, 0, 18646, "matcolours", "grey-80-percent", 0x00000000);
	hq_pcc = CreateDynamicObject(19377, 1340.311279, -855.600097, 39.949813, 0.000000, 0.000000, 2.099999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(hq_pcc, 0, 18646, "matcolours", "grey-80-percent", 0x00000000);
	hq_pcc = CreateDynamicObject(2659, 1331.290161, -915.999938, 38.404502, 0.000000, 0.000000, -10.300000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(hq_pcc, 0, "AQUI QUEM MANDA!", 70, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	hq_pcc = CreateDynamicObject(2659, 1331.290161, -915.999938, 35.944515, 0.000000, 0.000000, -10.300000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(hq_pcc, 0, "P.C.C", 40, "Arial", 25, 1, 0xFFFFFFFF, 0x00000000, 0);
	hq_pcc = CreateDynamicObject(2659, 1331.742797, -916.082153, 38.034500, 0.000000, 0.000000, -10.300000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(hq_pcc, 0, "E nois, PORRA!", 70, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	portaopcc = CreateDynamicObject(19377, 1337.953247, -917.192687, 39.949813, 0.000000, 0.000000, 78.600013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(portaopcc, 0, 16640, "a51", "ws_castironwalk", 0x00000000);




    // PORTOES
    portaoeb1 = CreateDynamicObject(19353, 1370.436035, -1881.071044, 14.274226, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
    SetDynamicObjectMaterial(portaoeb1, 0, 16640, "a51", "ws_castironwalk", 0x00000000);

    portaoeb2 = CreateDynamicObject(19353, 1376.799926, -1881.841064, 14.274226, 0.000000, -1.699998, -96.899978, -1, -1, -1, 300.00, 300.00); 
    SetDynamicObjectMaterial(portaoeb2, 0, 16640, "a51", "ws_castironwalk", 0x00000000);
    
    return 1;
}

// Funcao centralizada para abrir os portoes (usada pelo comando e pela buzina)
stock AbrirPortaoEB(playerid, bool:viaComando = true)
{
    if(PlayerInfo[playerid][pMembro] != 3 && PlayerInfo[playerid][pLider] != 3)
    {
        if(viaComando) 
            SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao faz parte do Exercito Brasileiro!");
        return 0;
    }

    if(IsPlayerInRangeOfPoint(playerid, 4.0, 1370.436035, -1881.071044, 14.274226))
    {
        MoveDynamicObject(portaoeb1, 1370.436035, -1881.071044, 7.274226, 3.0);
        SetTimerEx("FecharPortaoeb", 5000, false, "i", 1);
        SendClientMessage(playerid, 0x00E676FF, "[EXERCITO] Portao 1 aberto! Fechara automaticamente em 5 segundos.");
        return 1;
    }
    else if(IsPlayerInRangeOfPoint(playerid, 4.0, 1376.799926, -1881.841064, 14.274226))
    {
        MoveDynamicObject(portaoeb2, 1376.799926, -1881.841064, 7.274226, 3.0);
        SetTimerEx("FecharPortaoeb", 5000, false, "i", 2);
        SendClientMessage(playerid, 0x00E676FF, "[EXERCITO] Portao 2 aberto! Fechara automaticamente em 5 segundos.");
        return 1;
    }
    else if(viaComando)
    {
        SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao esta perto de nenhum portao do Exercito Brasileiro!");
    }
    return 0;
}

CMD:portaoeb(playerid, params[])
{
    AbrirPortaoEB(playerid, true);
    return 1;
}

public FecharPortaoeb(idportao)
{
    switch(idportao)
    {
        case 1: MoveDynamicObject(portaoeb1, 1370.436035, -1881.071044, 14.274226, 3.0);
        case 2: MoveDynamicObject(portaoeb2, 1376.799926, -1881.841064, 14.274226, 3.0);
    }
    return 1;
}

forward pccfechar();
public pccfechar()
{
    MoveDynamicObject(portaopcc, 1337.953247, -917.192687, 39.949813, 2.0);
    return 1;
}

stock AbrirPortaoPCC(playerid, bool:aviso = true)
{
    if(PlayerInfo[playerid][pMembro] != 11 && PlayerInfo[playerid][pLider] != 11)
    {
        if(aviso) SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao faz parte do P.C.C!");
        return 0;
    }

    if(IsPlayerInRangeOfPoint(playerid, 15.0, 1337.953247, -917.192687, 39.949813))
    {
        MoveDynamicObject(portaopcc, 1337.953247, -917.192687, 29.949813, 3.0);
        SetTimer("pccfechar", 5000, false);
        SendClientMessage(playerid, 0x00E676FF, "[P.C.C] Portao 1 aberto! Fechara automaticamente em 5 segundos.");
        return 1;
    }
    else if(aviso)
    {
        SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao esta proximo ao portao do P.C.C!");
    }
    return 0;
}

CMD:portaopcc(playerid, params[])
{
    AbrirPortaoPCC(playerid, true);
    return 1;
}

// Hook para abrir com a buzina (KEY_CROUCH / H ou CapsLock) dentro de um veiculo
public OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if((newkeys & KEY_CROUCH) && !(oldkeys & KEY_CROUCH))
    {
        if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
        {
            AbrirPortaoEB(playerid, false);
			AbrirPortaoPCC(playerid, false);
        }
    }

    #if defined EB_OnPlayerKeyStateChange
        return EB_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
    #else
        return 1;
    #endif
}

#if defined _ALS_OnPlayerKeyStateChange
    #undef OnPlayerKeyStateChange
#else
    #define _ALS_OnPlayerKeyStateChange
#endif
#define OnPlayerKeyStateChange EB_OnPlayerKeyStateChange

#if defined EB_OnPlayerKeyStateChange
    forward EB_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
#endif
