// No TOPO do mp_bope.inc (linha 1):
new portabope1, portabope2, portabope3;
new portaocv;
new portaogroove1, portaogroove2, portaogroove3, portaogroove4;
forward FecharPortaoGroove(idportao);

stock CarregarMP_bope()
{
    new tmpobjid;
	tmpobjid = CreateDynamicObject(19377, 2510.760009, -1787.021484, 12.488039, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2510.760009, -1777.899658, 12.488039, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2500.259033, -1777.899658, 12.506367, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2500.259033, -1787.020263, 12.506367, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2489.779785, -1787.020263, 12.524662, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2489.779785, -1777.889282, 12.524662, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2479.300048, -1777.889282, 12.542959, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2479.300048, -1787.010009, 12.542959, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2468.798828, -1787.010009, 12.561285, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2468.798828, -1777.900268, 12.561285, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2458.319580, -1777.900756, 12.579581, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2458.319580, -1787.009887, 12.579581, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2453.167724, -1787.009887, 12.620760, 0.000000, 0.600013, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2453.147705, -1777.908813, 12.620970, 0.000000, 0.600013, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2458.078613, -1773.101318, 12.582441, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2467.668457, -1773.118286, 12.582441, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2477.270263, -1773.135742, 12.582441, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2486.901611, -1773.152832, 12.582441, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2496.503173, -1773.169433, 12.582441, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2506.103027, -1773.186523, 12.582441, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2511.133056, -1773.165161, 12.582756, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2458.045410, -1791.740112, 12.387240, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2467.635742, -1791.757202, 12.387240, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2477.256103, -1791.774414, 12.387240, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2486.856445, -1791.791503, 12.387240, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10806, "airfence_sfse", "ws_griddyfence", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2496.456054, -1791.808837, 12.387240, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10806, "airfence_sfse", "ws_griddyfence", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2506.068359, -1791.825317, 12.387240, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10806, "airfence_sfse", "ws_griddyfence", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2511.188964, -1791.833862, 12.387240, 0.000000, 0.600013, -90.099929, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10806, "airfence_sfse", "ws_griddyfence", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2515.910156, -1786.971435, 12.504528, 0.000000, 0.600013, -179.999862, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10806, "airfence_sfse", "ws_griddyfence", 0x00000000);
	tmpobjid = CreateDynamicObject(2662, 2516.061035, -1788.750122, 15.272811, 0.000000, 0.000000, 88.200004, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 19787, "samplcdtvs1", "samplcdtv1screen", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2458.325927, -1787.009887, 17.589590, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2458.325927, -1778.038696, 17.589590, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2468.795654, -1778.038696, 17.571308, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2468.795654, -1786.938842, 17.571308, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2476.814453, -1786.938842, 17.557310, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2476.814453, -1778.098266, 17.557310, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "ws_runwaytarmac", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2487.303466, -1778.098266, 17.538988, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 19278, "skydiveplatforms", "chromegrill8", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2487.303466, -1786.969360, 17.538988, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 19278, "skydiveplatforms", "chromegrill8", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2497.773193, -1786.969360, 17.520708, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 19278, "skydiveplatforms", "chromegrill8", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2497.773193, -1778.118652, 17.520708, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 19278, "skydiveplatforms", "chromegrill8", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2502.951904, -1778.118652, 17.511665, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 19278, "skydiveplatforms", "chromegrill8", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2502.951904, -1786.968627, 17.511665, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 19278, "skydiveplatforms", "chromegrill8", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2510.823242, -1786.968627, 17.497949, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 19278, "skydiveplatforms", "chromegrill8", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2510.823242, -1777.988037, 17.497949, 0.000000, -89.900001, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 19278, "skydiveplatforms", "chromegrill8", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2465.768066, -1787.009887, 12.488819, 0.000000, 0.600013, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19377, 2481.968994, -1787.009887, 12.319169, 0.000000, 0.600013, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(2662, 2516.115966, -1787.000854, 15.272811, 0.000000, 0.000000, 88.200004, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 19787, "samplcdtvs1", "samplcdtv1screen", 0x00000000);
	tmpobjid = CreateDynamicObject(2662, 2516.080322, -1788.741699, 15.272811, 0.000000, 0.000000, 88.200004, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 19787, "samplcdtvs1", "samplcdtv1screen", 0x00000000);
	SetDynamicObjectMaterialText(tmpobjid, 0, "BASE", 50, "Arial", 30, 1, 0xFFFFFFFF, 0x00000000, 1);
	tmpobjid = CreateDynamicObject(2662, 2516.125488, -1787.312011, 15.272811, 0.000000, 0.000000, 88.200004, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 19787, "samplcdtvs1", "samplcdtv1screen", 0x00000000);
	SetDynamicObjectMaterialText(tmpobjid, 0, "B.O.P.E", 50, "Arial", 30, 1, 0xFFFFFFFF, 0x00000000, 1);
	tmpobjid = CreateDynamicObject(1424, 2523.764892, -1782.697998, 12.882807, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 9514, "711_sfw", "supasave_wintemp", 0x00000000);
	tmpobjid = CreateDynamicObject(1424, 2523.764892, -1772.877075, 12.882807, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 9514, "711_sfw", "supasave_wintemp", 0x00000000);
	tmpobjid = CreateDynamicObject(19465, 2481.972900, -1779.251708, 15.087965, 0.000000, 0.000000, -0.500002, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19366, 2481.928710, -1774.692749, 15.905383, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19366, 2481.928710, -1774.692749, 12.405379, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19465, 2465.762695, -1779.220214, 15.087965, -0.099999, 1.000000, -0.500002, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19366, 2465.778808, -1774.642700, 12.405379, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(19366, 2465.778808, -1774.642700, 15.905377, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 16640, "a51", "banding3c_64HV", 0x00000000);
	tmpobjid = CreateDynamicObject(3287, 2475.922851, -1783.571044, 22.244735, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 14668, "711c", "gun_ceiling1128", 0x00000000);
	tmpobjid = CreateDynamicObject(967, 2514.944091, -1782.921997, 12.557052, 0.000000, 0.000000, -178.199981, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 1, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 3, 10101, "2notherbuildsfe", "Bow_Abpave_Gen", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 4, 10101, "2notherbuildsfe", "Bow_Abpave_Gen", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 5, 10101, "2notherbuildsfe", "Bow_Abpave_Gen", 0x00000000);
	tmpobjid = CreateDynamicObject(2198, 2455.744873, -1787.966430, 12.639122, 0.000000, 0.000000, -87.400009, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 1, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 3, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 4, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	tmpobjid = CreateDynamicObject(2198, 2455.647216, -1785.847900, 12.639122, 0.000000, 0.000000, -87.400009, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 1, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 3, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 4, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	tmpobjid = CreateDynamicObject(2198, 2455.556396, -1783.849609, 12.639122, 0.000000, 0.000000, -87.400009, -1, -1, -1, 40.00, 40.00); 
	SetDynamicObjectMaterial(tmpobjid, 1, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 3, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 4, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	tmpobjid = CreateDynamicObject(2639, 2463.614746, -1787.848388, 13.249834, 0.000000, 0.000000, -176.699890, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 14668, "711c", "gun_ceiling1128", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 1, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 3, 14668, "711c", "gun_ceiling1128", 0x00000000);
	tmpobjid = CreateDynamicObject(2639, 2463.516845, -1786.141113, 13.249834, 0.000000, 0.000000, -176.699890, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 14668, "711c", "gun_ceiling1128", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 1, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 3, 14668, "711c", "gun_ceiling1128", 0x00000000);
	tmpobjid = CreateDynamicObject(2639, 2463.411376, -1784.304077, 13.249834, 0.000000, 0.000000, -176.699890, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 14668, "711c", "gun_ceiling1128", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 1, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 3, 14668, "711c", "gun_ceiling1128", 0x00000000);
	tmpobjid = CreateDynamicObject(2639, 2460.376464, -1784.479003, 13.249834, 0.000000, 0.000000, -176.699890, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 14668, "711c", "gun_ceiling1128", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 1, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 3, 14668, "711c", "gun_ceiling1128", 0x00000000);
	tmpobjid = CreateDynamicObject(2639, 2460.480712, -1786.306396, 13.249834, 0.000000, 0.000000, -176.699890, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 14668, "711c", "gun_ceiling1128", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 1, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 3, 14668, "711c", "gun_ceiling1128", 0x00000000);
	tmpobjid = CreateDynamicObject(2639, 2460.579101, -1788.014038, 13.249834, 0.000000, 0.000000, -176.699890, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(tmpobjid, 0, 14668, "711c", "gun_ceiling1128", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 1, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	SetDynamicObjectMaterial(tmpobjid, 3, 14668, "711c", "gun_ceiling1128", 0x00000000);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	tmpobjid = CreateDynamicObject(656, 2514.115478, -1792.557861, 12.302810, 0.000000, 0.000000, -10.399997, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(792, 2519.969726, -1772.239746, 12.772809, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(630, 2482.694091, -1774.163085, 13.623661, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(630, 2482.694091, -1791.303955, 13.623661, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1706, 2481.359619, -1788.081176, 12.634561, 0.000000, 0.000000, -87.600021, -1, -1, -1, 40.00, 40.00); 
	tmpobjid = CreateDynamicObject(1704, 2481.370849, -1790.792358, 12.634561, 0.000000, 0.000000, -141.600036, -1, -1, -1, 40.00, 40.00); 
	tmpobjid = CreateDynamicObject(1706, 2478.856689, -1791.177978, 12.634561, 0.000000, 0.000000, -179.599960, -1, -1, -1, 40.00, 40.00); 
	tmpobjid = CreateDynamicObject(2109, 2478.650146, -1788.309570, 12.634178, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1749, 2478.728759, -1787.960693, 13.031953, 0.000000, 0.000000, 39.599994, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1512, 2478.375976, -1788.860839, 13.236224, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1509, 2478.115478, -1788.480834, 13.226220, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1512, 2478.155761, -1787.910156, 13.236224, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(942, 2469.166015, -1790.468750, 15.017478, 0.000000, 0.000000, -1.399999, -1, -1, -1, 40.00, 40.00); 
	tmpobjid = CreateDynamicObject(1808, 2473.263671, -1791.175415, 12.636269, 0.000000, 0.000000, 174.399932, -1, -1, -1, 40.00, 40.00); 
	tmpobjid = CreateDynamicObject(1888, 2466.517089, -1784.801391, 12.635679, 0.000000, 0.000000, 89.500000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(356, 2465.903320, -1784.727172, 15.309455, 2.600085, -12.499982, -86.299964, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(2051, 2471.700439, -1773.258178, 15.070978, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(2051, 2472.750732, -1773.258178, 15.070978, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(2051, 2473.571289, -1773.258178, 15.070978, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(2051, 2474.381347, -1773.258178, 15.070978, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(2459, 2472.349121, -1773.935180, 12.633920, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(356, 2473.583007, -1773.790283, 13.248424, -81.700004, 38.799995, 4.100006, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(356, 2473.067138, -1773.798217, 13.252663, -81.700004, 38.799995, 4.100006, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(356, 2472.620605, -1773.829956, 13.252815, -81.700004, 38.799995, 4.100006, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(356, 2472.106689, -1773.887939, 13.249835, -81.700004, 38.799995, 4.100006, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1432, 2467.777587, -1775.613281, 12.638573, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1618, 2476.659912, -1773.125122, 14.246088, 0.000000, 0.000000, 91.999992, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1618, 2478.758056, -1773.052001, 14.246088, 0.000000, 0.000000, 91.999992, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1618, 2480.826660, -1772.979980, 14.246088, 0.000000, 0.000000, 91.999992, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1840, 2482.247070, -1780.985839, 15.200544, 0.000000, 0.000000, 178.199905, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1840, 2482.258789, -1777.413818, 15.200544, 0.000000, 0.000000, 178.199905, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(2373, 2481.925292, -1784.266601, 12.604743, 0.000000, 0.000000, 90.100028, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(956, 2482.502197, -1777.076049, 12.609114, 0.000000, 0.000000, 88.700004, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(3016, 2481.484863, -1782.673461, 12.744815, 0.000000, 0.000000, -81.900016, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(3016, 2481.484863, -1782.673461, 13.014816, 0.000000, 0.000000, -81.900016, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(3016, 2481.484863, -1782.673461, 13.274813, 0.000000, 0.000000, -81.900016, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(3016, 2481.484863, -1782.673461, 13.544812, 0.000000, 0.000000, -81.900016, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(2262, 2453.806640, -1784.437500, 14.838027, 0.000000, 0.000000, 92.000022, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(2615, 2461.012695, -1791.614990, 14.929833, 0.000000, 0.000000, -179.300018, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1704, 2454.135253, -1789.061401, 12.666947, 0.000000, 0.000000, 92.799964, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1704, 2454.022949, -1786.764404, 12.666947, 0.000000, 0.000000, 92.799964, -1, -1, -1, 300.00, 300.00); 
	tmpobjid = CreateDynamicObject(1704, 2453.924316, -1784.746826, 12.666947, 0.000000, 0.000000, 92.799964, -1, -1, -1, 300.00, 300.00); 


    // PORTÕES (ainda dentro de CarregarBaseBope)
    portabope1 = CreateDynamicObject(19377, 2515.910156, -1777.359863, 12.504528, 0.000000, 0.600013, -179.999862, -1, -1, -1, 300.00, 300.00); 
    SetDynamicObjectMaterial(portabope1, 0, 18773, "tunnelsections", "metalflooring44-2", 0x00000000);
    
    portabope2 = CreateDynamicObject(1495, 2465.724121, -1779.941650, 12.545381, 0.000000, 0.000000, 88.100006, -1, -1, -1, 300.00, 300.00); 
    SetDynamicObjectMaterial(portabope2, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
    
    portabope3 = CreateDynamicObject(1495, 2481.947265, -1779.999145, 12.545381, 0.000000, 0.000000, 90.199974, -1, -1, -1, 300.00, 300.00); 
    SetDynamicObjectMaterial(portabope3, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	
	portaocv = CreateDynamicObject(19377, 2183.733886, -1761.380371, 17.497705, 0.000000, 0.000000, -89.500022, -1, -1, -1, 300.00, 300.00); 
    SetDynamicObjectMaterial(portaocv, 0, 16640, "a51", "ws_castironwalk", 0x00000000);
	
	// PORTÕES DA GROOVE HQ
    portaogroove1 = CreateDynamicObject(19377, 2429.979003, -1657.383544, 13.737383, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(portaogroove1, 0, 16640, "a51", "ws_castironwalk", 0x00000000);

	portaogroove2 = CreateDynamicObject(19377, 2434.754150, -1629.299560, 13.737383, 0.000000, 0.000000, -92.100013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(portaogroove2, 0, 16640, "a51", "ws_castironwalk", 0x00000000);
	
	portaogroove3 = CreateDynamicObject(19377, 2479.379638, -1723.529907, 13.737383, 0.000000, 0.000000, 83.100021, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(portaogroove3, 0, 16640, "a51", "ws_castironwalk", 0x00000000);
	
	portaogroove4 = CreateDynamicObject(19377, 2539.560546, -1714.842651, 13.737383, 0.000000, 0.000000, -179.799972, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(portaogroove4, 0, 16640, "a51", "ws_castironwalk", 0x00000000);
	
	
	//NUBANK DA AREA DE SPAWN//
	new Civil_NuBank;
	Civil_NuBank = CreateDynamicObject(19367, 1126.252929, -1729.231323, 12.748452, 1.399999, 90.000030, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19801, "balaclava1", "balaclava1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1126.258422, -1726.012207, 12.827120, 1.399999, 90.000030, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19801, "balaclava1", "balaclava1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1129.757812, -1726.018310, 12.827120, 1.399999, 90.000030, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19801, "balaclava1", "balaclava1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1129.752441, -1729.237670, 12.748452, 1.399999, 90.000030, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19801, "balaclava1", "balaclava1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1133.252441, -1729.243774, 12.748452, 1.399999, 90.000030, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19801, "balaclava1", "balaclava1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1133.257446, -1726.024169, 12.827116, 1.399999, 90.000030, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19801, "balaclava1", "balaclava1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1134.340942, -1726.068237, 14.572772, 1.399999, -0.699958, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 7650, "vgnusedcar", "lightpurple2_32", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1134.326293, -1729.275756, 14.444239, 1.399999, -0.699958, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 7650, "vgnusedcar", "lightpurple2_32", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1124.576293, -1729.258544, 14.455123, 1.399999, -0.699958, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 7650, "vgnusedcar", "lightpurple2_32", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1124.581176, -1726.058349, 14.533308, 1.399999, -0.699958, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 7650, "vgnusedcar", "lightpurple2_32", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1126.282592, -1724.492431, 14.552823, 0.699998, 0.500038, -90.600006, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 7650, "vgnusedcar", "lightpurple2_32", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1129.458129, -1724.516113, 14.570528, 0.000000, 0.500038, -90.099967, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 7650, "vgnusedcar", "lightpurple2_32", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1132.650512, -1724.510131, 14.578509, 0.200000, 0.500038, -89.899971, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 7650, "vgnusedcar", "lightpurple2_32", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1126.258422, -1726.095703, 16.246110, 1.399999, 90.000030, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19801, "balaclava1", "balaclava1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1129.749023, -1726.101684, 16.246110, 1.399999, 90.000030, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19801, "balaclava1", "balaclava1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1133.219116, -1726.107543, 16.246110, 1.399999, 90.000030, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19801, "balaclava1", "balaclava1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1133.213012, -1729.316406, 16.167680, 1.399999, 90.000030, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19801, "balaclava1", "balaclava1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1129.723266, -1729.310180, 16.167680, 1.399999, 90.000030, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19801, "balaclava1", "balaclava1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1126.243164, -1729.304077, 16.167680, 1.399999, 90.000030, -0.099996, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19801, "balaclava1", "balaclava1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1126.091552, -1730.811401, 14.424139, -0.100000, 0.500038, -89.899971, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 7650, "vgnusedcar", "lightpurple2_32", 0x00000000);
	Civil_NuBank = CreateDynamicObject(19367, 1132.831420, -1730.830200, 14.392111, -0.100000, 0.500038, -89.899971, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 7650, "vgnusedcar", "lightpurple2_32", 0x00000000);
	Civil_NuBank = CreateDynamicObject(1286, 1124.567260, -1731.641601, 13.300378, 0.000000, 0.000000, -179.899993, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19119, "plainhelmets", "plainhelmet4", 0x00000000);
	Civil_NuBank = CreateDynamicObject(2659, 1125.639160, -1730.990600, 15.332515, 0.000000, 0.000000, 0.199999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(Civil_NuBank, 0, "A CIDADE", 60, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	Civil_NuBank = CreateDynamicObject(1338, 1135.201416, -1730.165283, 13.469292, 0.000000, 0.000000, 44.200008, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19655, "mattubes", "purpledirt1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(1337, 1123.366210, -1730.295776, 13.473670, 0.000000, 0.000000, 19.199991, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19655, "mattubes", "purpledirt1", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 1, 19655, "mattubes", "purpledirt1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(2659, 1126.139648, -1730.989257, 15.002511, 0.000000, 0.000000, 0.199999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(Civil_NuBank, 0, "QUE CRESCE", 60, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	Civil_NuBank = CreateDynamicObject(2659, 1126.608764, -1730.986572, 14.542516, 0.000000, 0.000000, 0.199999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(Civil_NuBank, 0, "COM VOCE!", 60, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	Civil_NuBank = CreateDynamicObject(2659, 1132.798461, -1730.965454, 14.932518, 0.000000, 0.000000, 0.199999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(Civil_NuBank, 0, "NUBANK", 70, "Arial", 30, 1, 0xFFFFFFFF, 0x00000000, 0);
	Civil_NuBank = CreateDynamicObject(2659, 1133.338623, -1730.962890, 14.472514, 0.000000, 0.000000, 0.199999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(Civil_NuBank, 0, "INVESTIMENTOS", 70, "Arial", 30, 1, 0xFFFFFFFF, 0x00000000, 0);
	Civil_NuBank = CreateDynamicObject(2659, 1134.289306, -1730.940185, 12.862509, 0.000000, 0.000000, 0.199999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(Civil_NuBank, 0, "VIRTUALBOOST", 70, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	Civil_NuBank = CreateDynamicObject(1432, 1126.209228, -1729.430664, 12.913436, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19107, "armyhelmets", "armyhelmet7", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 1, 19107, "armyhelmets", "armyhelmet2", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 2, 19107, "armyhelmets", "armyhelmet2", 0x00000000);
	Civil_NuBank = CreateDynamicObject(1432, 1126.209228, -1726.500000, 12.913436, 0.000000, 0.000000, 26.100008, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19107, "armyhelmets", "armyhelmet7", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 1, 19107, "armyhelmets", "armyhelmet2", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 2, 19107, "armyhelmets", "armyhelmet2", 0x00000000);
	Civil_NuBank = CreateDynamicObject(994, 1126.176025, -1730.573486, 16.056344, -179.200088, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 19801, "balaclava1", "balaclava1", 0x00000000);
	Civil_NuBank = CreateDynamicObject(1281, 1118.785644, -1728.270141, 13.594985, 0.000000, 0.000000, -91.300003, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 7650, "vgnusedcar", "lightpurple2_32", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 1, 6922, "vgnretail6", "wddngchplldge03_64", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 2, 6922, "vgnretail6", "wddngchplldge03_64", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 3, 7520, "vgnretail72", "solairtyre64", 0x00000000);
	Civil_NuBank = CreateDynamicObject(1281, 1115.256469, -1728.190551, 13.594985, 0.000000, 0.000000, -91.300003, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 7650, "vgnusedcar", "lightpurple2_32", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 1, 6922, "vgnretail6", "wddngchplldge03_64", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 2, 6922, "vgnretail6", "wddngchplldge03_64", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 3, 7520, "vgnretail72", "solairtyre64", 0x00000000);
	Civil_NuBank = CreateDynamicObject(1281, 1111.327026, -1728.101074, 13.594985, 0.000000, 0.000000, -91.300003, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Civil_NuBank, 0, 7650, "vgnusedcar", "lightpurple2_32", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 1, 6922, "vgnretail6", "wddngchplldge03_64", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 2, 6922, "vgnretail6", "wddngchplldge03_64", 0x00000000);
	SetDynamicObjectMaterial(Civil_NuBank, 3, 7520, "vgnretail72", "solairtyre64", 0x00000000);
	Civil_NuBank = CreateDynamicObject(2659, 1126.288940, -1730.987670, 13.612516, 0.000000, 0.000000, 0.199999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(Civil_NuBank, 0, "{FF00FF}VIRTUALBOOST.ONLINE", 70, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	Civil_NuBank = CreateDynamicObject(2659, 1133.519287, -1730.962768, 15.612520, 0.000000, 0.000000, 0.199999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(Civil_NuBank, 0, "{00FF00} SEU DINHEIRO", 70, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	Civil_NuBank = CreateDynamicObject(2659, 1133.559326, -1730.962768, 15.352519, 0.000000, 0.000000, 0.199999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(Civil_NuBank, 0, "{00FF00} RENDENDO MAIS!", 70, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	Civil_NuBank = CreateDynamicObject(2258, 1127.005371, -1724.642822, 14.843438, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	Civil_NuBank = CreateDynamicObject(2574, 1133.708007, -1727.547973, 12.773436, 0.000000, 0.000000, -92.200004, -1, -1, -1, 300.00, 300.00); 
	Civil_NuBank = CreateDynamicObject(2266, 1129.127197, -1725.128295, 14.801092, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	Civil_NuBank = CreateDynamicObject(2284, 1130.947143, -1725.098754, 14.461090, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	Civil_NuBank = CreateDynamicObject(1706, 1132.154418, -1725.111938, 12.851805, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	Civil_NuBank = CreateDynamicObject(625, 1123.771728, -1729.903442, 13.665328, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	Civil_NuBank = CreateDynamicObject(625, 1138.432739, -1729.903442, 13.665328, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	//GOVERNO NOVO MAP DO LADO DA NUBANK//////
	new Governo_VB;
	Governo_VB = CreateDynamicObject(19353, 1143.841064, -1729.273681, 12.782148, 1.700000, 90.000000, 0.400000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18996, "mattextures", "sampblack", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1147.330566, -1729.249755, 12.782148, 1.700000, 90.000000, 0.400000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18996, "mattextures", "sampblack", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1150.820556, -1729.225463, 12.782148, 1.700000, 90.000000, 0.400000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18996, "mattextures", "sampblack", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1150.798217, -1726.026855, 12.877079, 1.700000, 90.000000, 0.400000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18996, "mattextures", "sampblack", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1147.328369, -1726.050537, 12.877079, 1.700000, 90.000000, 0.400000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18996, "mattextures", "sampblack", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1143.828247, -1726.075439, 12.877079, 1.700000, 90.000000, 0.400000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18996, "mattextures", "sampblack", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1152.444580, -1729.205322, 14.573431, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 19063, "xmasorbs", "orbcap", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1152.444580, -1726.045288, 14.573431, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 19063, "xmasorbs", "orbcap", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1150.819824, -1724.562866, 14.573431, 0.000000, 0.000000, -89.800010, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 19063, "xmasorbs", "orbcap", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1147.650146, -1724.574951, 14.573431, 0.000000, 0.000000, -89.800010, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 19063, "xmasorbs", "orbcap", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1144.499755, -1724.585571, 14.573431, 0.000000, 0.000000, -89.800010, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 19063, "xmasorbs", "orbcap", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1142.974121, -1726.115356, 14.573431, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 19063, "xmasorbs", "orbcap", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1142.974121, -1729.295288, 14.573431, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 19063, "xmasorbs", "orbcap", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1150.768188, -1726.124389, 16.185630, 1.700000, 90.000000, 0.400000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18996, "mattextures", "sampblack", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1150.760009, -1729.273193, 16.092184, 1.700000, 90.000000, 0.400000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18996, "mattextures", "sampblack", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1147.320434, -1729.307128, 16.091882, 1.700000, 90.000000, 0.400000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18996, "mattextures", "sampblack", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1144.640502, -1729.326660, 16.091882, 1.700000, 90.000000, -0.099999, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18996, "mattextures", "sampblack", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1147.328002, -1726.148193, 16.185630, 1.700000, 90.000000, 0.400000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18996, "mattextures", "sampblack", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1144.807006, -1726.166870, 16.185630, 1.700000, 90.000000, 0.400000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18996, "mattextures", "sampblack", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1144.521362, -1730.815551, 14.573431, 0.000000, 0.000000, -89.800010, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 19063, "xmasorbs", "orbcap", 0x00000000);
	Governo_VB = CreateDynamicObject(19353, 1150.851806, -1730.723876, 14.573431, 0.000000, 0.000000, -89.800010, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 19063, "xmasorbs", "orbcap", 0x00000000);
	Governo_VB = CreateDynamicObject(1422, 1144.605346, -1735.335327, 13.116509, 0.000000, 0.000000, 179.700057, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 19063, "xmasorbs", "orbcap", 0x00000000);
	Governo_VB = CreateDynamicObject(1422, 1151.076171, -1735.368530, 13.116509, 0.000000, 0.000000, 179.700057, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 19063, "xmasorbs", "orbcap", 0x00000000);
	Governo_VB = CreateDynamicObject(2659, 1144.491577, -1730.955810, 15.357734, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(Governo_VB, 0, "AGENCIA DE EMPREGOS", 80, "Arial", 25, 1, 0xFF000000, 0x00000000, 1);
	Governo_VB = CreateDynamicObject(2659, 1144.491333, -1730.955810, 12.987730, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(Governo_VB, 0, "VIRTUALBOOST.ONLINE", 80, "Arial", 25, 1, 0xFF000000, 0x00000000, 1);
	Governo_VB = CreateDynamicObject(2659, 1144.491333, -1730.955810, 14.687735, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(Governo_VB, 0, "GOVERNO", 80, "Arial", 30, 1, 0xFF000000, 0x00000000, 1);
	Governo_VB = CreateDynamicObject(2659, 1144.491333, -1730.955810, 14.447736, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(Governo_VB, 0, "VIRTUAL BOOST", 80, "Arial", 30, 1, 0xFF000000, 0x00000000, 1);
	Governo_VB = CreateDynamicObject(1432, 1145.130249, -1728.979858, 12.987899, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18646, "matcolours", "lightblue", 0x00000000);
	SetDynamicObjectMaterial(Governo_VB, 1, 19787, "samplcdtvs1", "samplcdtv1screen", 0x00000000);
	SetDynamicObjectMaterial(Governo_VB, 2, 19787, "samplcdtvs1", "samplcdtv1screen", 0x00000000);
	Governo_VB = CreateDynamicObject(1432, 1145.130249, -1726.049560, 12.987899, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(Governo_VB, 0, 18646, "matcolours", "lightblue", 0x00000000);
	SetDynamicObjectMaterial(Governo_VB, 1, 19787, "samplcdtvs1", "samplcdtv1screen", 0x00000000);
	SetDynamicObjectMaterial(Governo_VB, 2, 19787, "samplcdtvs1", "samplcdtv1screen", 0x00000000);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	Governo_VB = CreateDynamicObject(2570, 1148.930053, -1725.169921, 12.978202, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	Governo_VB = CreateDynamicObject(1712, 1151.659790, -1727.887084, 12.846703, 0.000000, 0.000000, -95.599998, -1, -1, -1, 300.00, 300.00); 
	Governo_VB = CreateDynamicObject(1392, 1147.536865, -1728.378417, 16.409006, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	
	//GROOVE////////////////////////////////////////////////////////////////////////////////////////////////////////
	new HQ_GROOVE;
	HQ_GROOVE = CreateDynamicObject(19377, 2429.979003, -1676.583618, 13.737383, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2429.979003, -1666.963378, 13.737383, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2429.979003, -1647.743164, 13.737383, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2429.979003, -1638.092773, 13.737383, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2429.979003, -1633.752197, 13.737383, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2444.287109, -1629.648925, 13.737383, 0.000000, 0.000000, -92.100013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2453.900634, -1630.001220, 13.737383, 0.000000, 0.000000, -92.100013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2463.515136, -1630.353515, 13.737383, 0.000000, 0.000000, -92.100013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2473.118164, -1630.705444, 13.737383, 0.000000, 0.000000, -92.100013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2482.730957, -1631.057739, 13.737383, 0.000000, 0.000000, -92.100013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2495.842773, -1631.538208, 13.737383, 0.000000, 0.000000, -92.100013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2505.466796, -1631.890869, 13.737383, 0.000000, 0.000000, -92.100013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2515.090087, -1632.243530, 13.737383, 0.000000, 0.000000, -92.100013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2524.703125, -1632.595825, 13.737383, 0.000000, 0.000000, -92.100013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2534.326416, -1632.948486, 13.737383, 0.000000, 0.000000, -92.100013, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2539.287841, -1637.975708, 13.737383, 0.000000, 0.000000, -179.799972, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2539.321777, -1647.585205, 13.737383, 0.000000, 0.000000, -179.799972, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2539.354736, -1657.184814, 13.737383, 0.000000, 0.000000, -179.799972, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2539.389160, -1666.794921, 13.737383, 0.000000, 0.000000, -179.799972, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2539.423828, -1676.384643, 13.737383, 0.000000, 0.000000, -179.799972, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2539.457519, -1685.984130, 13.737383, 0.000000, 0.000000, -179.799972, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2539.492431, -1695.583740, 13.737383, 0.000000, 0.000000, -179.799972, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2539.526611, -1705.213500, 13.737383, 0.000000, 0.000000, -179.799972, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2534.970947, -1720.537963, 13.737383, 0.000000, 0.000000, 105.500022, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2525.579345, -1721.263549, 13.737383, 0.000000, 0.000000, 83.100021, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2516.060302, -1720.112304, 13.737383, 0.000000, 0.000000, 83.100021, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2469.902587, -1723.013183, 13.737383, 0.000000, 0.000000, 90.400016, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2460.432861, -1723.079467, 13.737383, 0.000000, 0.000000, 90.400016, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2450.802490, -1723.146362, 13.737383, 0.000000, 0.000000, 90.400016, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2444.797851, -1718.471923, 13.737383, 0.000000, 0.000000, 15.500031, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2443.764160, -1709.067749, 13.737383, 0.000000, 0.000000, -3.099966, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2444.287841, -1699.401977, 13.737383, 0.000000, 0.000000, -3.099966, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2444.808105, -1689.795288, 13.737383, 0.000000, 0.000000, -3.099966, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	HQ_GROOVE = CreateDynamicObject(19377, 2440.237304, -1686.024414, 13.737383, 0.000000, 0.000000, 97.800018, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_GROOVE, 0, 19655, "mattubes", "greendirt1", 0x00000000);
	
	// HQ COMANDO VERMELHO - CV ////////////////////////////////////////////////////////////////////////////////////////////////////////
	new HQ_CV;
	HQ_CV = CreateDynamicObject(19377, 2164.533935, -1761.587158, 17.497705, 0.000000, 0.000000, -89.500022, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2174.183349, -1761.493041, 17.497705, 0.000000, 0.000000, -89.500022, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2191.958007, -1764.815795, 17.497705, 0.000000, 0.000000, -136.300064, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2195.233642, -1773.015258, 17.497705, 0.000000, 0.000000, -179.800140, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2195.267333, -1782.655517, 17.497705, 0.000000, 0.000000, -179.800140, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2195.300537, -1792.275024, 17.497705, 0.000000, 0.000000, -179.800140, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2195.335205, -1801.894897, 17.497705, 0.000000, 0.000000, -179.800140, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2195.370361, -1811.484741, 17.497705, 0.000000, 0.000000, -179.800140, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2195.403564, -1821.074340, 17.497705, 0.000000, 0.000000, -179.800140, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2191.380859, -1828.329223, 17.497705, 0.000000, 0.000000, 121.699798, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2182.508056, -1830.877563, 17.497705, 0.000000, 0.000000, 90.399841, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2172.879150, -1830.943969, 17.497705, 0.000000, 0.000000, 90.399841, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2163.260742, -1831.010620, 17.497705, 0.000000, 0.000000, 90.399841, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2153.660400, -1831.077758, 17.497705, 0.000000, 0.000000, 90.399841, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2144.052001, -1831.144042, 17.497705, 0.000000, 0.000000, 90.399841, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2136.926513, -1827.010986, 17.497705, 0.000000, 0.000000, 29.299854, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2134.510253, -1818.068237, 17.497705, 0.000000, 0.000000, 0.599852, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2134.408203, -1808.459228, 17.497705, 0.000000, 0.000000, 0.599852, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2134.306640, -1798.869750, 17.497705, 0.000000, 0.000000, 0.599852, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2134.205322, -1789.290893, 17.497705, 0.000000, 0.000000, 0.599852, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2137.569091, -1781.182983, 17.537706, 0.000000, 0.000000, -45.300144, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2144.394287, -1774.431518, 17.537706, 0.000000, 0.000000, -45.300144, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2151.233886, -1767.666381, 17.537706, 0.000000, 0.000000, -45.300144, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19377, 2155.870361, -1764.469970, 17.407703, 0.000000, 0.000000, -53.900104, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(HQ_CV, 0, 18996, "mattextures", "sampred", 0x00000000);
	HQ_CV = CreateDynamicObject(19353, 2175.763916, -1761.461547, 14.895077, 0.000000, 0.000000, 90.700004, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(HQ_CV, 0, "COMANDO", 60, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	HQ_CV = CreateDynamicObject(19353, 2175.126708, -1761.479614, 14.165074, 0.000000, 0.000000, 90.700004, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(HQ_CV, 0, "VERMELHO", 60, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	HQ_CV = CreateDynamicObject(19353, 2162.647216, -1761.601928, 11.215067, 0.000000, 0.000000, 90.700004, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(HQ_CV, 0, "VIRTUALBOOST", 100, "Arial", 25, 1, 0xFFFFFFFF, 0x00000000, 0);
	
	//Objects////////////////////////////////////////////////////////////////////////////////////////////////////////
	new VBSpawn;
	VBSpawn = CreateDynamicObject(1422, 1145.035522, -1752.286010, 12.964646, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(VBSpawn, 0, 14668, "711c", "CJ_CHIP_M2", 0x00000000);
	VBSpawn = CreateDynamicObject(3117, 1145.158447, -1752.240722, 14.416175, -90.600006, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(VBSpawn, 0, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	VBSpawn = CreateDynamicObject(2691, 1144.757568, -1752.415039, 14.393792, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(VBSpawn, 0, "Bem vindo ao {00FF00}VIRTUAL BOOST ROLEPLAY", 130, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	VBSpawn = CreateDynamicObject(2691, 1144.767578, -1752.415039, 14.223788, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(VBSpawn, 0, "Estamos desenvolvendo este projeto de forma seria!", 130, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	VBSpawn = CreateDynamicObject(2691, 1144.767578, -1752.415039, 14.043787, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(VBSpawn, 0, "A cidade esta em constante evolucao e desenvolvimento!", 130, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	VBSpawn = CreateDynamicObject(2691, 1144.767578, -1752.415039, 13.853785, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(VBSpawn, 0, "Seu apoio faz toda diferenca na evolucao desta cidade.", 130, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	VBSpawn = CreateDynamicObject(2691, 1144.767578, -1752.415039, 13.663785, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(VBSpawn, 0, "Qualquer duvida nao exite em procurar a Staff!", 130, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	VBSpawn = CreateDynamicObject(2691, 1144.767578, -1752.415039, 13.473782, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(VBSpawn, 0, "Sera que vamos ser referencia um dia?", 130, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	VBSpawn = CreateDynamicObject(2691, 1144.767578, -1752.415039, 13.303780, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(VBSpawn, 0, "Foco, transparencia e execucao de ponta!", 130, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	VBSpawn = CreateDynamicObject(2691, 1144.767578, -1752.415039, 12.923780, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(VBSpawn, 0, "SITE: {00FF00}VIRTUALBOOST.ONLINE", 130, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	VBSpawn = CreateDynamicObject(3171, 1139.190063, -1755.813598, 12.631291, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(VBSpawn, 0, 19058, "xmasboxes", "wrappingpaper28", 0x00000000);
	SetDynamicObjectMaterial(VBSpawn, 2, 19058, "xmasboxes", "wrappingpaper28", 0x00000000);
	SetDynamicObjectMaterial(VBSpawn, 3, 19058, "xmasboxes", "wrappingpaper28", 0x00000000);
	VBSpawn = CreateDynamicObject(2691, 1140.523437, -1757.632324, 13.263783, 0.000000, 0.000000, 90.000015, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(VBSpawn, 0, "{00FF00}VIRTUALBOOST.ONLINE", 130, "Arial", 20, 1, 0xFFFFFFFF, 0x00000000, 0);
	VBSpawn = CreateDynamicObject(2691, 1142.503173, -1764.063476, 17.083797, 0.000000, 0.000000, 90.000015, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(VBSpawn, 0, "{00FF00}VIRTUALBOOST.ONLINE", 120, "Arial", 30, 1, 0xFFFFFFFF, 0x00000000, 0);
	VBSpawn = CreateDynamicObject(1432, 1143.849487, -1758.103637, 12.747728, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(VBSpawn, 0, 10101, "2notherbuildsfe", "Bow_Abpave_Gen", 0x00000000);
	SetDynamicObjectMaterial(VBSpawn, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	VBSpawn = CreateDynamicObject(1432, 1143.849487, -1754.862792, 12.747728, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(VBSpawn, 0, 10101, "2notherbuildsfe", "Bow_Abpave_Gen", 0x00000000);
	SetDynamicObjectMaterial(VBSpawn, 2, 9514, "711_sfw", "ws_carpark2", 0x00000000);
	VBSpawn = CreateDynamicObject(1942, 1145.526489, -1752.365844, 13.904010, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(VBSpawn, 0, 14668, "711c", "CJ_CHIP_M2", 0x00000000);
	VBSpawn = CreateDynamicObject(1942, 1146.046508, -1752.365844, 14.474013, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(VBSpawn, 0, 14668, "711c", "CJ_CHIP_M2", 0x00000000);
	VBSpawn = CreateDynamicObject(1942, 1146.526977, -1752.365844, 15.104012, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterial(VBSpawn, 0, 14668, "711c", "CJ_CHIP_M2", 0x00000000);
	VBSpawn = CreateDynamicObject(2691, 1146.357788, -1752.415039, 13.053780, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(VBSpawn, 0, "{000000}ROLEPLAY", 130, "Arial", 25, 1, 0xFFFFFFFF, 0x00000000, 0);
	VBSpawn = CreateDynamicObject(2691, 1146.797973, -1752.415039, 13.603781, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(VBSpawn, 0, "{000000}SUA HISTORIA", 130, "Arial", 25, 1, 0xFFFFFFFF, 0x00000000, 0);
	VBSpawn = CreateDynamicObject(2691, 1147.308471, -1752.415039, 14.213782, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	SetDynamicObjectMaterialText(VBSpawn, 0, "{000000}SUA CIDADE", 130, "Arial", 25, 1, 0xFFFFFFFF, 0x00000000, 0);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	VBSpawn = CreateDynamicObject(617, 1141.379272, -1751.993774, 12.645499, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	VBSpawn = CreateDynamicObject(617, 1164.199829, -1752.223876, 12.645499, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	VBSpawn = CreateDynamicObject(617, 1141.379272, -1751.993774, 12.645499, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
	VBSpawn = CreateDynamicObject(617, 1164.199829, -1752.223876, 12.645499, 0.000000, 0.000000, 0.000000, -1, -1, -1, 300.00, 300.00); 
    return 1;
} // <--- FECHA A FUNÇÃO AQUI!

// DAQUI PARA BAIXO FICA TUDO FORA DA FUNÇÃO:

CMD:portaocv(playerid, params[])
{
    if(PlayerInfo[playerid][pMembro] != 23 && PlayerInfo[playerid][pLider] != 23)
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao faz parte do Comando Vermelho!");

    if(IsPlayerInRangeOfPoint(playerid, 15.0, 2183.733886, -1761.380371, 17.497705))
    {
        MoveDynamicObject(portaocv, 2183.733886, -1761.380371, 4.497705, 3.0);
        SetTimerEx("cvfechar", 5000, false, "i", 1);
        SendClientMessage(playerid, 0x00E676FF, "[C.V] Portao 1 aberto! Fechara automaticamente em 5 segundos.");
    }
    return 1;
}

CMD:pbope(playerid, params[])
{
    if(!IsACop(playerid))
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao e policial!");

    if(IsPlayerInRangeOfPoint(playerid, 15.0, 2515.910156, -1777.359863, 12.504528))
    {
        MoveDynamicObject(portabope1, 2515.910156, -1777.359863, 4.504528, 3.0);
        SetTimer("bopefechar1", 5000, false);
        SendClientMessage(playerid, 0x00E676FF, "[BOPE] Portao 1 aberto! Fechara automaticamente em 5 segundos.");
    }
    else if(IsPlayerInRangeOfPoint(playerid, 15.0, 2465.724121, -1779.941650, 12.545381))
    {
        MoveDynamicObject(portabope2, 2465.724121, -1779.941650, 4.545381, 3.0);
        SetTimer("bopefechar2", 5000, false);
        SendClientMessage(playerid, 0x00E676FF, "[BOPE] Portao 2 aberto! Fechara automaticamente em 5 segundos.");
    }
    else if(IsPlayerInRangeOfPoint(playerid, 15.0, 2481.947265, -1779.999145, 12.545381))
    {
        MoveDynamicObject(portabope3, 2481.947265, -1779.999145, 4.545381, 3.0);
        SetTimer("bopefechar3", 5000, false);
        SendClientMessage(playerid, 0x00E676FF, "[BOPE] Portao 3 aberto! Fechara automaticamente em 5 segundos.");
    }
    else
    {
        SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao esta perto de nenhum portao do BOPE!");
    }
    return 1;
}

CMD:pgroove(playerid, params[])
{
    if(PlayerInfo[playerid][pMembro] != 15 && PlayerInfo[playerid][pLider] != 15)
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao faz parte da Groove Street!");

    if(IsPlayerInRangeOfPoint(playerid, 15.0, 2429.979003, -1657.383544, 13.737383))
    {
        MoveDynamicObject(portaogroove1, 2429.979003, -1657.383544, 6.737383, 3.0);
        SetTimerEx("FecharPortaoGroove", 5000, false, "i", 1);
        SendClientMessage(playerid, 0x00E676FF, "[GROOVE] Portao 1 aberto! Fechara automaticamente em 5 segundos.");
    }
    else if(IsPlayerInRangeOfPoint(playerid, 15.0, 2434.754150, -1629.299560, 13.737383))
    {
        MoveDynamicObject(portaogroove2, 2434.754150, -1629.299560, 6.737383, 3.0);
        SetTimerEx("FecharPortaoGroove", 5000, false, "i", 2);
        SendClientMessage(playerid, 0x00E676FF, "[GROOVE] Portao 2 aberto! Fechara automaticamente em 5 segundos.");
    }
    else if(IsPlayerInRangeOfPoint(playerid, 15.0, 2479.379638, -1723.529907, 13.737383))
    {
        MoveDynamicObject(portaogroove3, 2479.379638, -1723.529907, 6.737383, 3.0);
        SetTimerEx("FecharPortaoGroove", 5000, false, "i", 3);
        SendClientMessage(playerid, 0x00E676FF, "[GROOVE] Portao 3 aberto! Fechara automaticamente em 5 segundos.");
    }
    else if(IsPlayerInRangeOfPoint(playerid, 15.0, 2539.560546, -1714.842651, 13.737383))
    {
        MoveDynamicObject(portaogroove4, 2539.560546, -1714.842651, 6.737383, 3.0);
        SetTimerEx("FecharPortaoGroove", 5000, false, "i", 4);
        SendClientMessage(playerid, 0x00E676FF, "[GROOVE] Portao 4 aberto! Fechara automaticamente em 5 segundos.");
    }
    else
    {
        SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao esta perto de nenhum portao da Groove!");
    }
    return 1;
}


public FecharPortaoGroove(idportao)
{
    switch(idportao)
    {
        case 1: MoveDynamicObject(portaogroove1, 2429.979003, -1657.383544, 13.737383, 3.0);
        case 2: MoveDynamicObject(portaogroove2, 2434.754150, -1629.299560, 13.737383, 3.0);
        case 3: MoveDynamicObject(portaogroove3, 2479.379638, -1723.529907, 13.737383, 3.0);
        case 4: MoveDynamicObject(portaogroove4, 2539.560546, -1714.842651, 13.737383, 3.0);
    }
    return 1;
}


forward FecharPortaoBope(idportao);
public FecharPortaoBope(idportao)
{
    switch(idportao)
    {
        case 1: MoveDynamicObject(portabope1, 2515.910156, -1777.359863, 12.504528, 2.0);
        case 2: MoveDynamicObject(portabope2, 2465.724121, -1779.941650, 12.545381, 2.0);
        case 3: MoveDynamicObject(portabope3, 2481.947265, -1779.999145, 12.545381, 2.0);
    }
    return 1;
}

forward cvfechar();
public cvfechar()
{
    MoveDynamicObject(portaocv, 2183.733886, -1761.380371, 17.497705, 2.0);
    return 1;
}

forward cmd_pgroove(playerid, params[]);

public OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if((newkeys & KEY_CROUCH) && !(oldkeys & KEY_CROUCH) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
    {
        // Portoes BOPE
        if(IsACop(playerid))
        {
            if(IsPlayerInRangeOfPoint(playerid, 15.0, 2515.910156, -1777.359863, 12.504528) ||
               IsPlayerInRangeOfPoint(playerid, 15.0, 2465.724121, -1779.941650, 12.545381) ||
               IsPlayerInRangeOfPoint(playerid, 15.0, 2481.947265, -1779.999145, 12.545381))
            {
                cmd_pbope(playerid, "");
                return 1;
            }
        }

        // Portao CV (Org 23)
        if(PlayerInfo[playerid][pMembro] == 23 || PlayerInfo[playerid][pLider] == 23)
        {
            if(IsPlayerInRangeOfPoint(playerid, 15.0, 2183.733886, -1761.380371, 17.497705))
            {
                MoveDynamicObject(portaocv, 2183.733886, -1761.380371, 17.497705, 3.0);
                SetTimer("cvfechar", 5000, false);
                return 1;
            }
        }

        // Portoes Groove (Org 15)
        if(PlayerInfo[playerid][pMembro] == 15 || PlayerInfo[playerid][pLider] == 15)
        {
            if(IsPlayerInRangeOfPoint(playerid, 15.0, 2429.979003, -1657.383544, 13.737383))
            {
                MoveDynamicObject(portaogroove1, 2429.979003, -1657.383544, 6.737383, 3.0);
                SetTimerEx("FecharPortaoGroove", 5000, false, "i", 1);
                SendClientMessage(playerid, 0x00E676FF, "[GROOVE] Portao 1 aberto! Fechara automaticamente em 5 segundos.");
                return 1;
            }
            else if(IsPlayerInRangeOfPoint(playerid, 15.0, 2434.754150, -1629.299560, 13.737383))
            {
                MoveDynamicObject(portaogroove2, 2434.754150, -1629.299560, 6.737383, 3.0);
                SetTimerEx("FecharPortaoGroove", 5000, false, "i", 2);
                SendClientMessage(playerid, 0x00E676FF, "[GROOVE] Portao 2 aberto! Fechara automaticamente em 5 segundos.");
                return 1;
            }
            else if(IsPlayerInRangeOfPoint(playerid, 15.0, 2479.379638, -1723.529907, 13.737383))
            {
                MoveDynamicObject(portaogroove3, 2479.379638, -1723.529907, 6.737383, 3.0);
                SetTimerEx("FecharPortaoGroove", 5000, false, "i", 3);
                SendClientMessage(playerid, 0x00E676FF, "[GROOVE] Portao 3 aberto! Fechara automaticamente em 5 segundos.");
                return 1;
            }
            else if(IsPlayerInRangeOfPoint(playerid, 15.0, 2539.560546, -1714.842651, 13.737383))
            {
                MoveDynamicObject(portaogroove4, 2539.560546, -1714.842651, 6.737383, 3.0);
                SetTimerEx("FecharPortaoGroove", 5000, false, "i", 4);
                SendClientMessage(playerid, 0x00E676FF, "[GROOVE] Portao 4 aberto! Fechara automaticamente em 5 segundos.");
                return 1;
            }
        }
    }

    #if defined MPBOPE_OnPlayerKeyStateChange
        return MPBOPE_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerKeyStateChange
    #undef OnPlayerKeyStateChange
#else
    #define _ALS_OnPlayerKeyStateChange
#endif
#define OnPlayerKeyStateChange MPBOPE_OnPlayerKeyStateChange
#if defined MPBOPE_OnPlayerKeyStateChange
    forward MPBOPE_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
#endif

