#include "Box2DPhysicsWorld.h"
namespace h2d {
Box2DPhysicsWorld::Box2DPhysicsWorld(Vec2 g){b2WorldDef d=b2DefaultWorldDef();d.gravity={g.x,g.y};world_=b2CreateWorld(&d);}
Box2DPhysicsWorld::~Box2DPhysicsWorld(){if(B2_IS_NON_NULL(world_))b2DestroyWorld(world_);}
BodyID Box2DPhysicsWorld::CreateBoxBody(const BodyDef2D& d,const BoxShapeDef2D& s){b2BodyDef bd=b2DefaultBodyDef();bd.type=d.type==BodyType::Dynamic?b2_dynamicBody:d.type==BodyType::Kinematic?b2_kinematicBody:b2_staticBody;bd.position={d.position.x,d.position.y};bd.rotation=b2MakeRot(d.rotation);bd.fixedRotation=d.fixedRotation;BodyID id=next_++;bd.userData=reinterpret_cast<void*>(static_cast<uintptr_t>(id));b2BodyId body=b2CreateBody(world_,&bd);b2ShapeDef sd=b2DefaultShapeDef();sd.density=s.density;sd.material.friction=s.friction;sd.userData=reinterpret_cast<void*>(static_cast<uintptr_t>(id));sd.isSensor=s.sensor;sd.filter.categoryBits=s.category;sd.filter.maskBits=s.mask;b2Polygon box=b2MakeBox(s.halfExtents.x,s.halfExtents.y);b2CreatePolygonShape(body,&sd,&box);bodies_[id]=body;return id;}
void Box2DPhysicsWorld::DestroyBody(BodyID id){auto it=bodies_.find(id);if(it!=bodies_.end()){b2DestroyBody(it->second);bodies_.erase(it);}}
void Box2DPhysicsWorld::SetLinearVelocity(BodyID id,Vec2 v){auto it=bodies_.find(id);if(it!=bodies_.end())b2Body_SetLinearVelocity(it->second,{v.x,v.y});}
Vec2 Box2DPhysicsWorld::GetPosition(BodyID id)const{auto it=bodies_.find(id);if(it==bodies_.end())return{};b2Vec2 p=b2Body_GetPosition(it->second);return{p.x,p.y};}
Vec2 Box2DPhysicsWorld::GetLinearVelocity(BodyID id)const{auto it=bodies_.find(id);if(it==bodies_.end())return{};b2Vec2 v=b2Body_GetLinearVelocity(it->second);return{v.x,v.y};}
void Box2DPhysicsWorld::Step(float dt){b2World_Step(world_,dt,4);}
RayHit Box2DPhysicsWorld::RayCast(Vec2 a,Vec2 b,uint64_t mask){b2QueryFilter f=b2DefaultQueryFilter();f.categoryBits=~0ull;f.maskBits=mask;b2RayResult r=b2World_CastRayClosest(world_,{a.x,a.y},{b.x-a.x,b.y-a.y},f);RayHit out;out.hit=r.hit;if(r.hit){out.point={r.point.x,r.point.y};out.normal={r.normal.x,r.normal.y};out.fraction=r.fraction;out.body=static_cast<BodyID>(reinterpret_cast<uintptr_t>(b2Shape_GetUserData(r.shapeId)));}return out;}
struct OverlapCtx{bool hit=false;};
static bool OnOverlap(b2ShapeId,void* p){static_cast<OverlapCtx*>(p)->hit=true;return false;}
bool Box2DPhysicsWorld::OverlapBox(Rect r,uint64_t mask){b2AABB aabb{{r.x,r.y},{r.x+r.w,r.y+r.h}};b2QueryFilter f=b2DefaultQueryFilter();f.categoryBits=~0ull;f.maskBits=mask;OverlapCtx c;b2World_OverlapAABB(world_,aabb,f,OnOverlap,&c);return c.hit;}
}
