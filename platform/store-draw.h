static void drawStores(void){
 for(unsigned i=0;i<sizeof(storeSites)/sizeof(storeSites[0]);i++){
  const struct StoreSite *s=storeSites+i;
  if(mapId!=s->id)continue;
  hx=s->x-fieldOX;hy=s->y-fieldOY;variant=0;
  if(hx< -125||hx>288||hy< -30||hy>260)continue;
  const struct ShopQuad *mesh=s->mart==2?meshWindow:s->mart?meshMart:meshCenter;
  unsigned count=(s->mart==2?sizeof(meshWindow):s->mart?sizeof(meshMart):sizeof(meshCenter))/sizeof(*mesh);
  shopOffset=(s->y-(s->mart==2?66:s->mart?64:80))*mapW+s->x;
  shopClip=s->clip;
  for(unsigned j=0;j<count;j++){
   const struct ShopQuad *q=mesh+j;
   V v[4];
   for(int k=0;k<4;k++)v[k]=(V){q->xyz[3*k],q->xyz[3*k+1],q->xyz[3*k+2],0,0};
   quad(v[0],v[1],v[2],v[3],q->color,q->light,q->tex[0],q->tex[1],q->tex[2],q->tex[3]);
  }
 }
}
