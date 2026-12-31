// SPDX-License-Identifier: GPL-3.0-only
// Ikon minimap untuk lokasi SPA II 4.1 (Android, D4 Plugin v2).
// Koordinat dari SPA II oleh I'm Not Mental dan port TeamHimes.
#include "d4.hpp"
#include "d4_touch.hpp"
using namespace d4;

struct Spot{float x,y,z;int sprite;};
static const Spot spots[]={
    {-259.81f,-969.44f,30.22f,40},
    {-279.76f,-995.95f,24.53f,357},
    {-48.77f,-589.66f,36.95f,40},
    {-31.38f,-622.34f,35.19f,357},
    {-1441.34f,-544.16f,33.74f,40},
    {-1457.65f,-500.73f,32.20f,357},
    {-778.81f,312.66f,84.70f,40},
    {-796.12f,308.41f,84.97f,357},
    {-935.00f,-380.33f,37.96f,40},
    {-876.14f,-363.05f,36.35f,357},
    {-614.35f,36.95f,42.57f,40},
    {-634.40f,56.09f,43.71f,357},
    {-913.68f,-456.48f,38.60f,40},
    {-823.08f,-438.48f,36.64f,357},
    {-687.40f,595.66f,142.64f,40},
    {-684.22f,602.92f,142.93f,357},
    {-733.73f,594.47f,141.18f,40},
    {-742.45f,602.90f,141.51f,357},
    {-753.12f,622.26f,141.52f,40},
    {-754.12f,629.66f,141.91f,357},
    {-854.37f,695.41f,147.79f,40},
    {-864.51f,698.63f,148.61f,357},
    {-1295.32f,454.92f,96.50f,40},
    {-1294.99f,456.48f,97.03f,357},
    {-558.56f,664.24f,144.46f,40},
    {-555.31f,665.15f,144.61f,357},
    {346.22f,441.90f,146.70f,40},
    {352.81f,437.25f,146.38f,357},
    {372.32f,427.90f,144.68f,40},
    {391.35f,430.22f,143.17f,357},
    {118.24f,564.32f,182.96f,40},
    {131.77f,568.00f,183.10f,357},
    {-176.13f,501.82f,136.42f,40},
    {-189.31f,502.66f,133.91f,357},
    {-968.96f,-1433.24f,6.68f,40},
    {-982.95f,-1450.93f,4.39f,357},
    {-763.03f,-750.88f,26.87f,40},
    {-787.08f,-801.86f,20.62f,357},
    {-1406.16f,528.38f,122.83f,40},
    {-1409.86f,540.13f,122.58f,357},
    {11.93f,81.07f,77.44f,40},
    {27.83f,80.47f,74.25f,357},
    {-510.25f,108.77f,62.80f,40},
    {-521.99f,92.32f,59.75f,357},
    {284.93f,-161.95f,63.62f,40},
    {281.59f,-146.91f,64.63f,357},
    {-301.82f,6328.30f,31.89f,40},
    {-294.81f,6338.88f,32.00f,357},
    {-107.30f,6529.28f,28.86f,40},
    {-105.08f,6534.64f,29.56f,357},
    {-628.46f,168.09f,60.15f,40},
    {-630.66f,152.38f,56.42f,357},
    {-833.23f,-862.51f,19.69f,40},
    {-758.81f,-870.73f,20.94f,357},
    {5.62f,36.06f,70.53f,40},
    {-11.92f,37.90f,71.09f,357},
    {1336.24f,-1579.89f,53.05f,40},
    {1351.74f,-1574.47f,53.83f,357},
    {-198.88f,86.30f,68.75f,40},
    {-216.13f,39.01f,58.21f,357},
    {-1607.75f,-433.61f,39.43f,40},
    {-1608.53f,-451.09f,37.59f,357},
    {-201.23f,185.09f,79.33f,40},
    {-205.95f,192.66f,79.88f,357},
    {-1562.38f,-404.38f,41.38f,40},
    {-1554.32f,-402.52f,41.53f,357},
    {-1532.89f,-325.70f,46.91f,40},
    {-1530.81f,-346.40f,44.66f,357},
    {-41.53f,-59.86f,62.66f,40},
    {-32.13f,-69.52f,58.91f,357},
    {1662.76f,4775.08f,41.01f,40},
    {1662.09f,4768.01f,41.80f,357},
    {-14.09f,6556.66f,32.24f,40},
    {-12.11f,6563.87f,31.78f,357},
    {-813.64f,-979.89f,13.19f,40},
    {-812.15f,-954.16f,15.23f,357},
    {-663.32f,-853.75f,23.44f,40},
    {-667.74f,-853.51f,23.84f,357},
    {1900.15f,3781.11f,31.82f,40},
    {1884.39f,3769.25f,32.68f,357},
    {966.71f,-1019.78f,40.13f,357},
    {814.66f,-920.35f,25.21f,357},
    {763.18f,-752.59f,26.14f,357},
    {-1085.56f,-2231.69f,12.52f,357},
    {-667.96f,-2378.51f,13.14f,357},
    {1028.65f,-2398.63f,29.10f,357},
    {507.94f,-1497.02f,28.57f,357},
    {891.54f,-887.07f,26.53f,357},
    {-8.49f,-1643.77f,28.82f,357},
    {476.30f,-1543.22f,28.86f,357},
    {846.74f,-1161.71f,24.63f,357},
    {870.33f,-2236.93f,29.94f,357},
    {-1132.31f,2698.00f,18.17f,357},
    {189.82f,2787.07f,45.13f,357},
    {902.01f,-144.11f,76.12f,357},
    {-339.12f,-1468.56f,30.09f,357},
    {-1243.40f,-256.81f,38.53f,357},
    {2465.27f,1589.42f,32.23f,357},
    {571.99f,-1567.41f,28.12f,357},
    {-2205.38f,4247.60f,47.17f,357},
    {526.01f,-1601.13f,28.47f,357},
    {217.44f,2605.42f,45.26f,357},
    {639.07f,2775.18f,41.46f,357},
    {2553.35f,4671.45f,33.41f,357},
    {-70.96f,6428.57f,30.91f,357},
    {-244.54f,6237.89f,30.96f,357},
    {724.94f,-1193.35f,23.75f,357},
    {543.85f,712.75f,201.00f,40},
    {-1630.43f,470.85f,128.00f,40},
    {-2601.71f,1874.83f,166.00f,40},
    {757.01f,-1332.32f,26.18f,614},
    {345.75f,-978.88f,28.27f,614},
    {-120.91f,-1260.49f,28.21f,614},
    {5.54f,221.35f,106.66f,614},
    {871.47f,-2099.57f,29.38f,614},
    {-675.22f,-2459.15f,12.84f,614},
    {195.53f,-3168.88f,4.79f,614},
    {373.05f,252.13f,101.91f,614},
    {-1283.38f,-649.92f,25.52f,614},
    {-1174.85f,-1152.30f,4.56f,614},
    {-284.00f,281.49f,88.89f,357},
    {-117.53f,-605.72f,35.29f,475},
    {925.04f,46.48f,80.10f,40},
};
constexpr int COUNT=sizeof(spots)/sizeof(spots[0]);
static int blips[COUNT];

static bool layout(){
    // Atas-tengah, di kanan tombol MENU: jauh dari klakson dan kontrol setir.
    return touchButton(2,"PINTU",.69f,.07f,.12f,.09f);
}
D4_TOUCH(layout)

static void refresh(){
    for(int i=0;i<COUNT;++i){
        if(!blips[i] || !call<DOES_BLIP_EXIST>(blips[i])){
            const Spot &s=spots[i];
            blips[i]=int(call<ADD_BLIP_FOR_COORD>(bits(s.x),bits(s.y),bits(s.z)));
            if(!blips[i])continue;
            call<SET_BLIP_SPRITE>(blips[i],s.sprite);
            call<SET_BLIP_AS_SHORT_RANGE>(blips[i],1);
        }
        call<SET_BLIP_DISPLAY>(blips[i],2);
    }
}
// ---- Tahap 2: masuk/keluar apartemen dan garasi (jalan kaki) ----
struct P{float x,y,z,h;};
struct Door{P door,back,in,out;const char *ipl;};
static const Door doors[]={
    {{-259.81f,-969.44f,30.22f,70.92f},{-261.12f,-972.86f,30.22f,203.08f},{-262.97f,-965.51f,76.23f,0.00f},{-264.08f,-967.54f,76.23f,0.00f},nullptr},
    {{-279.76f,-995.95f,24.53f,0.00f},{-271.56f,-999.22f,26.02f,249.66f},{228.15f,-1005.02f,-100.00f,359.53f},{231.85f,-1006.71f,-99.99f,0.00f},nullptr},
    {{-48.77f,-589.66f,36.95f,154.74f},{-51.94f,-586.45f,35.62f,69.13f},{-21.10f,-580.49f,90.11f,0.00f},{-18.08f,-582.15f,90.11f,0.00f},nullptr},
    {{-31.38f,-622.34f,35.19f,0.00f},{-24.07f,-624.98f,35.09f,251.62f},{228.15f,-1005.02f,-100.00f,359.53f},{231.85f,-1006.71f,-99.99f,0.00f},nullptr},
    {{-1441.34f,-544.16f,33.74f,28.90f},{-1440.70f,-547.92f,33.74f,208.39f},{-1460.37f,-522.06f,56.93f,0.00f},{-1457.59f,-520.36f,56.93f,0.00f},nullptr},
    {{-1457.65f,-500.73f,32.20f,0.00f},{-1457.44f,-490.84f,33.03f,300.67f},{228.15f,-1005.02f,-100.00f,359.53f},{231.85f,-1006.71f,-99.99f,0.00f},nullptr},
    {{-778.81f,312.66f,84.70f,12.38f},{-777.37f,310.21f,84.70f,185.71f},{-778.65f,339.99f,206.62f,0.00f},{-777.15f,339.99f,206.62f,0.00f},nullptr},
    {{-796.12f,308.41f,84.97f,0.00f},{-796.26f,302.51f,85.15f,179.53f},{228.15f,-1005.02f,-100.00f,359.53f},{231.85f,-1006.71f,-99.99f,0.00f},nullptr},
    {{-935.00f,-380.33f,37.96f,294.93f},{-935.37f,-384.39f,37.96f,115.72f},{-913.15f,-384.57f,85.48f,0.00f},{-916.30f,-384.91f,85.48f,0.00f},nullptr},
    {{-876.14f,-363.05f,36.35f,0.00f},{-873.36f,-368.53f,37.35f,207.67f},{228.15f,-1005.02f,-100.00f,359.53f},{231.85f,-1006.71f,-99.99f,0.00f},nullptr},
    {{-614.35f,36.95f,42.57f,267.83f},{-615.48f,34.85f,42.53f,177.51f},{-598.90f,41.81f,93.63f,0.00f},{-601.89f,42.34f,93.63f,0.00f},nullptr},
    {{-634.40f,56.09f,43.71f,0.00f},{-641.87f,57.05f,43.41f,84.92f},{228.15f,-1005.02f,-100.00f,359.53f},{231.85f,-1006.71f,-99.99f,0.00f},nullptr},
    {{-913.68f,-456.48f,38.60f,294.56f},{-915.97f,-456.32f,38.60f,121.36f},{-884.94f,-444.98f,94.46f,0.00f},{-884.24f,-446.09f,94.46f,0.00f},nullptr},
    {{-823.08f,-438.48f,36.64f,0.00f},{-825.59f,-439.33f,35.93f,117.73f},{228.15f,-1005.02f,-100.00f,359.53f},{231.85f,-1006.71f,-99.99f,0.00f},nullptr},
    {{-687.40f,595.66f,142.64f,220.79f},{-687.86f,598.18f,142.64f,31.52f},{-680.11f,590.65f,145.39f,0.00f},{-682.48f,592.66f,145.38f,0.00f},nullptr},
    {{-684.22f,602.92f,142.93f,0.00f},{-682.27f,605.08f,143.08f,8.87f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-733.73f,594.47f,141.18f,152.22f},{-732.52f,594.81f,140.78f,333.76f},{-741.92f,593.02f,145.27f,0.00f},{-740.94f,594.47f,145.27f,0.00f},"apa_stilt_ch2_09c_int"},
    {{-742.45f,602.90f,141.51f,0.00f},{-742.45f,602.90f,141.51f,331.76f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-753.12f,622.26f,141.52f,109.27f},{-750.58f,621.16f,141.24f,281.98f},{-761.08f,617.98f,144.15f,0.00f},{-758.23f,619.07f,144.14f,0.00f},nullptr},
    {{-754.12f,629.66f,141.91f,0.00f},{-752.72f,625.29f,141.80f,244.24f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-854.37f,695.41f,147.79f,190.96f},{-853.38f,699.44f,147.77f,2.29f},{-859.56f,688.72f,152.86f,0.00f},{-859.92f,691.51f,152.86f,0.00f},nullptr},
    {{-864.51f,698.63f,148.61f,0.00f},{-862.71f,700.48f,148.60f,328.02f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-1295.32f,454.92f,96.50f,184.04f},{-1294.22f,456.32f,96.12f,2.30f},{-1289.64f,446.77f,97.90f,0.00f},{-1289.92f,449.82f,97.90f,0.00f},nullptr},
    {{-1294.99f,456.48f,97.03f,0.00f},{-1297.03f,456.45f,96.96f,322.69f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-558.56f,664.24f,144.46f,173.16f},{-558.54f,666.32f,144.13f,343.91f},{-572.44f,658.96f,145.84f,0.00f},{-571.83f,662.16f,145.84f,0.00f},nullptr},
    {{-555.31f,665.15f,144.61f,0.00f},{-555.12f,666.15f,144.43f,343.26f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{346.22f,441.90f,146.70f,115.56f},{350.32f,443.19f,145.93f,314.72f},{340.65f,436.75f,149.39f,0.00f},{342.13f,437.89f,149.38f,0.00f},nullptr},
    {{352.81f,437.25f,146.38f,0.00f},{356.54f,439.23f,145.10f,294.08f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{372.32f,427.90f,144.68f,173.37f},{372.36f,433.02f,143.44f,351.50f},{373.29f,420.66f,145.90f,0.00f},{373.75f,423.83f,145.91f,0.00f},nullptr},
    {{391.35f,430.22f,143.17f,0.00f},{392.48f,430.47f,143.02f,298.54f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{118.24f,564.32f,182.96f,184.58f},{119.21f,567.05f,182.12f,0.40f},{117.51f,557.32f,184.30f,0.00f},{117.24f,560.09f,184.30f,0.00f},nullptr},
    {{131.77f,568.00f,183.10f,0.00f},{132.72f,568.14f,183.10f,335.12f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-176.13f,501.82f,136.42f,181.89f},{-177.77f,504.33f,135.86f,17.96f},{-173.29f,495.02f,137.67f,0.00f},{-174.31f,497.83f,137.65f,0.00f},nullptr},
    {{-189.31f,502.66f,133.91f,0.00f},{-187.56f,502.25f,134.13f,332.11f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-968.96f,-1433.24f,6.68f,295.27f},{-972.09f,-1432.18f,6.68f,104.62f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-763.03f,-750.88f,26.87f,89.17f},{-760.90f,-753.89f,26.87f,265.65f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-1406.16f,528.38f,122.83f,268.03f},{-1406.50f,532.22f,121.93f,3.24f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{11.93f,81.07f,77.44f,245.12f},{10.87f,84.91f,77.40f,336.09f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-510.25f,108.77f,62.80f,187.11f},{-511.96f,111.45f,62.35f,4.71f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{284.93f,-161.95f,63.62f,253.17f},{282.69f,-159.36f,62.62f,73.79f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-301.82f,6328.30f,31.89f,226.55f},{-304.39f,6329.92f,31.49f,46.06f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-107.30f,6529.28f,28.86f,226.03f},{-108.52f,6531.84f,28.81f,40.73f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-628.46f,168.09f,60.15f,267.81f},{-630.96f,169.80f,60.31f,85.45f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-833.23f,-862.51f,19.69f,92.73f},{-831.49f,-860.41f,19.69f,1.62f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{5.62f,36.06f,70.53f,251.29f},{2.42f,34.00f,70.15f,155.53f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{1336.24f,-1579.89f,53.05f,25.44f},{1338.21f,-1580.81f,53.05f,216.19f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-198.88f,86.30f,68.75f,161.63f},{-197.43f,88.22f,68.74f,346.10f},{198.33f,-1007.23f,-100.00f,21.38f},{202.29f,-1007.72f,-100.00f,0.00f},nullptr},
    {{-1607.75f,-433.61f,39.43f,236.36f},{-1608.12f,-430.91f,39.43f,47.46f},{176.62f,-1007.74f,-100.00f,32.55f},{172.94f,-1008.34f,-100.00f,0.00f},nullptr},
    {{-201.23f,185.09f,79.33f,271.67f},{-203.45f,186.20f,79.32f,89.14f},{176.62f,-1007.74f,-100.00f,32.55f},{172.94f,-1008.34f,-100.00f,0.00f},nullptr},
    {{-1562.38f,-404.38f,41.38f,48.81f},{-1561.53f,-408.68f,41.38f,233.34f},{176.62f,-1007.74f,-100.00f,32.55f},{172.94f,-1008.34f,-100.00f,0.00f},nullptr},
    {{-1532.89f,-325.70f,46.91f,302.24f},{-1535.26f,-325.01f,46.49f,44.93f},{176.62f,-1007.74f,-100.00f,32.55f},{172.94f,-1008.34f,-100.00f,0.00f},nullptr},
    {{-41.53f,-59.86f,62.66f,249.87f},{-43.98f,-57.47f,62.37f,63.68f},{176.62f,-1007.74f,-100.00f,32.55f},{172.94f,-1008.34f,-100.00f,0.00f},nullptr},
    {{1662.76f,4775.08f,41.01f,96.14f},{1664.08f,4776.38f,40.99f,277.32f},{176.62f,-1007.74f,-100.00f,32.55f},{172.94f,-1008.34f,-100.00f,0.00f},nullptr},
    {{-14.09f,6556.66f,32.24f,138.43f},{-12.83f,6559.88f,30.97f,305.99f},{176.62f,-1007.74f,-100.00f,32.55f},{172.94f,-1008.34f,-100.00f,0.00f},nullptr},
    {{-813.64f,-979.89f,13.19f,33.43f},{-814.43f,-984.80f,13.01f,175.63f},{176.62f,-1007.74f,-100.00f,32.55f},{172.94f,-1008.34f,-100.00f,0.00f},nullptr},
    {{-663.32f,-853.75f,23.44f,175.68f},{-662.52f,-851.81f,23.44f,358.78f},{176.62f,-1007.74f,-100.00f,32.55f},{172.94f,-1008.34f,-100.00f,0.00f},nullptr},
    {{1900.15f,3781.11f,31.82f,132.93f},{1901.29f,3783.09f,31.80f,296.16f},{176.62f,-1007.74f,-100.00f,32.55f},{172.94f,-1008.34f,-100.00f,0.00f},nullptr},
};
constexpr int DOORS=sizeof(doors)/sizeof(doors[0]);
enum State{OUTSIDE,FADING,LOADING,INSIDE};
static State state=OUTSIDE;
static int current=-1;
static bool entering=true;
static uint32_t since=0;

static bool near(int who,const P &p,float r){
    return call<IS_ENTITY_AT_COORD>(who,bits(p.x),bits(p.y),bits(p.z),bits(r),bits(r),bits(2.0f),0,1,0)!=0;
}
static void marker(const P &p){
    const uint32_t zero=bits(0.f),size=bits(1.0f);
    call<DRAW_MARKER>(1,bits(p.x),bits(p.y),bits(p.z-1.0f),zero,zero,zero,zero,zero,zero,
        size,size,bits(0.5f),255,200,0,150,0,0,2,0,0,0,0);
}
static void place(int who,const P &p){
    call<REQUEST_COLLISION_AT_COORD>(bits(p.x),bits(p.y),bits(p.z));
    call<SET_ENTITY_COORDS>(who,bits(p.x),bits(p.y),bits(p.z),0,0,0,1);
    if(p.h!=0.f)call<SET_ENTITY_HEADING>(who,bits(p.h));
}
static void logLine(const char *text){ if(api && api->log)api->log(text); }
static void notify(const char *text){
    call<BEGIN_TEXT_COMMAND_THEFEED_POST>(reinterpret_cast<uint64_t>("STRING"));
    call<ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME>(reinterpret_cast<uint64_t>(text));
    call<END_TEXT_COMMAND_THEFEED_POST_TICKER>(0,1);
}
static void finish(int who,State next){
    call<FREEZE_ENTITY_POSITION>(who,0);
    call<DO_SCREEN_FADE_IN>(500);
    state=next;
}
static void doorTick(uint32_t now,bool pressed){
    static uint32_t scanned=0;
    static int nearby[4],count=0;
    const int who=ped();
    if(!who)return;
    if(call<IS_ENTITY_DEAD>(who,0)){
        if(state!=OUTSIDE){finish(who,OUTSIDE);current=-1;}
        return;
    }
    const bool onFoot=!call<IS_PED_IN_ANY_VEHICLE>(who,0);
    if(state==OUTSIDE){
        if(now-scanned>=500){
            scanned=now;count=0;
            for(int i=0;i<DOORS && count<4;++i)if(near(who,doors[i].door,30.f))nearby[count++]=i;
        }
        for(int i=0;i<count;++i){
            const int d=nearby[i];
            marker(doors[d].door);
            if(pressed && onFoot && near(who,doors[d].door,1.5f)){
                current=d;entering=true;state=FADING;since=now;
                if(doors[d].ipl)call<REQUEST_IPL>(reinterpret_cast<uint64_t>(doors[d].ipl));
                call<DO_SCREEN_FADE_OUT>(500);
                break;
            }
        }
    }else if(state==INSIDE){
        const Door &d=doors[current];
        // Keluar dari interior lewat cara lain (misi, respawn): reset.
        if(!near(who,d.in,120.f)){state=OUTSIDE;current=-1;return;}
        marker(d.out);
        if(pressed && near(who,d.out,1.5f)){
            entering=false;state=FADING;since=now;
            call<DO_SCREEN_FADE_OUT>(500);
        }
    }else if(state==FADING){
        if(now-since<700)return;
        const Door &d=doors[current];
        // Peta online TIDAK dimuat. Kalau interiornya tidak ada, jangan teleport.
        if(entering && !call<GET_INTERIOR_AT_COORDS>(bits(d.in.x),bits(d.in.y),bits(d.in.z))){
            logLine("SPA2: interior tidak ada, batal masuk");
            notify("SPA2: interior ini belum tersedia");
            finish(who,OUTSIDE);current=-1;return;
        }
        call<FREEZE_ENTITY_POSITION>(who,1);
        place(who,entering?d.in:d.back);
        state=LOADING;since=now;
    }else{
        if(now-since<1000)return;
        const Door &d=doors[current];
        const P &p=entering?d.in:d.back;
        call<REQUEST_COLLISION_AT_COORD>(bits(p.x),bits(p.y),bits(p.z));
        bool ok=call<HAS_COLLISION_LOADED_AROUND_ENTITY>(who)!=0;
        if(entering){
            const int interior=int(call<GET_INTERIOR_AT_COORDS>(bits(p.x),bits(p.y),bits(p.z)));
            if(interior){
                call<PIN_INTERIOR_IN_MEMORY>(interior);
                ok=ok && call<IS_INTERIOR_READY>(interior);
            }else ok=false;
        }
        if(ok){finish(who,entering?INSIDE:OUTSIDE);return;}
        if(now-since>8000){
            // Gagal memuat: kembalikan ke luar, jangan biarkan jatuh.
            if(entering){logLine("SPA2: interior gagal dimuat, kembali ke luar");entering=false;place(who,d.back);since=now;}
            else finish(who,OUTSIDE);
        }
    }
}
static bool init(){ return engine==1611 || engine==1730; }
static void tick(uint32_t uptimeMs){
    static uint32_t last=0;
    static bool first=true,held=false;
    bool pressed=false;
    TouchEvent e{};
    for(int i=0;i<64 && pollTouch(e);++i){
        if(e.action==TouchCancelAll){held=false;continue;}
        if(e.id!=2)continue;
        if(e.action==TouchDown)held=true;
        if(e.action==TouchCancel)held=false;
        if(e.action!=TouchUp || !held)continue;
        held=false;pressed=true;
    }
    if(first || uptimeMs-last>=3000){ first=false; last=uptimeMs; refresh(); }
    doorTick(uptimeMs,pressed);
}
D4_PLUGIN_V2(init,tick,0,ADD_BLIP_FOR_COORD,SET_BLIP_SPRITE,SET_BLIP_AS_SHORT_RANGE,DOES_BLIP_EXIST,REMOVE_BLIP,SET_BLIP_DISPLAY,PLAYER_PED_ID,IS_ENTITY_DEAD,IS_PED_IN_ANY_VEHICLE,IS_ENTITY_AT_COORD,DRAW_MARKER,REQUEST_COLLISION_AT_COORD,SET_ENTITY_COORDS,SET_ENTITY_HEADING,BEGIN_TEXT_COMMAND_THEFEED_POST,ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME,END_TEXT_COMMAND_THEFEED_POST_TICKER,REQUEST_IPL,FREEZE_ENTITY_POSITION,HAS_COLLISION_LOADED_AROUND_ENTITY,GET_INTERIOR_AT_COORDS,PIN_INTERIOR_IN_MEMORY,IS_INTERIOR_READY,DO_SCREEN_FADE_OUT,DO_SCREEN_FADE_IN)
