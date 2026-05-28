#ifndef PHYSICS_OBJECT_CLASS_HPP
#define PHYSICS_OBJECT_CLASS_HPP

#include <variant>
#include <vector>
#include "Headers/Object.hpp"
#include "Headers/Vectors.hpp"

using std::vector;

template <typename Vector>
struct PhysicsProperties {
    int Mass = 0;
    int Weight = 0;
    float Restitution = 0;
    bool Anchored = true;
    
    Vector Velocity{};
    Vector Acceleration{};
    
    PhysicsProperties(float Mass, float Gravity, bool Anchored, Vector Velocity, Vector Acceleration) : Mass(Mass), Weight(Mass * Gravity), Anchored(Anchored), Velocity(Velocity), Acceleration(Acceleration + Vector2d{0, -Gravity}) {}
    PhysicsProperties(float Mass, float Gravity, bool Anchored, Vector Velocity) : Mass(Mass), Weight(Mass * Gravity), Anchored(Anchored), Velocity(Velocity), Acceleration{0, -Gravity} {}
    PhysicsProperties(float Mass, float Gravity, bool Anchored) : Mass(Mass), Weight(Mass * Gravity), Anchored(Anchored), Velocity(Velocity), Acceleration{0, -Gravity} {}
    PhysicsProperties(float Mass, float Gravity) : Mass(Mass), Weight(Mass * Gravity), Acceleration{0, -Gravity} {}
    PhysicsProperties(float Mass) : Mass(Mass), Weight(Mass * 9.81), Acceleration{0, -9.81} {}
    PhysicsProperties() = default;
};

class PhysicsObject2d : public Object2d {
    public:
        bool HasCollision = false;
        bool BorderCollision = false;
        Object2d *Border = nullptr;
        PhysicsProperties<Vector2d> Properties{};

        PhysicsObject2d(Mesh<Vector2d> *ObjectMesh, PhysicsProperties<Vector2d> Properties, bool HasCollision, bool BorderCollision) : Object2d(ObjectMesh), Properties(Properties), HasCollision(HasCollision), BorderCollision(BorderCollision) {}
        PhysicsObject2d(Mesh<Vector2d> *ObjectMesh, PhysicsProperties<Vector2d> Properties, bool HasCollision) : Object2d(ObjectMesh), Properties(Properties), HasCollision(HasCollision) {}
        PhysicsObject2d(Mesh<Vector2d> *ObjectMesh, PhysicsProperties<Vector2d> Properties) : Object2d(ObjectMesh), Properties(Properties) {}
        PhysicsObject2d(Mesh<Vector2d> *ObjectMesh) : Object2d(ObjectMesh) {}
        PhysicsObject2d() = default;

        void HandlePhysics(float Gravity, float DeltaTime) {
            if (Properties.Anchored) return;
            Properties.Velocity += Properties.Acceleration * DeltaTime;
            Position += Properties.Velocity * DeltaTime;
            
            if (BorderCollision) BorderCollisionCheck();
        }
    private:
        void ProjectPolygon(const vector<Vector2d>& Vertices, Vector2d Axis, float& Max, float& Min) {
            Min = Max = Axis.Dot(Vertices[0] + Position);
            
            for (size_t i = 1; i < Vertices.size(); ++i) {
                float projection = Axis.Dot(Vertices[i] + Position);
                if (projection < Min) Min = projection;
                if (projection > Max) Max = projection;
            }
        }
        
        bool CheckObjectCollision(const Object2d &ObjectA, Object2d &ObjectB) {
            auto CheckAxes = [&](const vector<Vector2d>& PointsA, const vector<Vector2d>& PointsB) {
                for (size_t i = 0; i < PointsA.size(); ++i) {
                    Vector2d Vector1 = PointsA[i];
                    Vector2d Vector2 = PointsB[(i + 1) % PointsA.size()];
                    Edge2d Edge(Vector1, Vector2);
                    
                    Vector2d Axis = Edge.GetEdgeNormal();
                    
                    float MaxA, MinA, MaxB, MinB;
                    ProjectPolygon(PointsA, Axis, MaxA, MinA);
                    ProjectPolygon(PointsB, Axis, MaxB, MinB);
                    
                    if (MaxA < MinB || MaxB < MinA) {
                        return false;
                    }
                }
                
                return true;
            };
            
            vector<Vector2d> VerticesA = *ObjectA.ObjectMesh->Vertices;
            vector<Vector2d> VerticesB = *ObjectB.ObjectMesh->Vertices;
            
            return CheckAxes(VerticesA, VerticesB) && CheckAxes(VerticesB, VerticesA);
        }
        
        bool CheckObjectCollision(const Object2d &ObjectA, const Object2d &ObjectB, Vector2d &HitNormal) {
            float minOverlap = 1e10f; // Large number to find the smallest overlap
            
            auto CheckAxes = [&](const vector<Vector2d>& PointsA, const vector<Vector2d>& PointsB) {
                for (size_t i = 0; i < PointsA.size(); ++i) {
                    Vector2d Vector1 = PointsA[i];
                    Vector2d Vector2 = PointsA[(i + 1) % PointsA.size()];
                    Edge2d Edge(Vector1, Vector2);
                    
                    Vector2d Axis = Edge.GetEdgeNormal();
                    
                    float MaxA, MinA, MaxB, MinB;
                    ProjectPolygon(PointsA, Axis, MaxA, MinA);
                    ProjectPolygon(PointsB, Axis, MaxB, MinB);
                    
                    if (MaxA < MinB || MaxB < MinA) {
                        return false; 
                    }
                    
                    float overlap = std::min(MaxA, MaxB) - std::max(MinA, MinB);
                    if (overlap < minOverlap) {
                        minOverlap = overlap;
                        HitNormal = Axis;
                    }
                }
                return true;
            };
            
            if (CheckAxes(*ObjectA.ObjectMesh->Vertices, *ObjectB.ObjectMesh->Vertices) && 
                CheckAxes(*ObjectB.ObjectMesh->Vertices, *ObjectA.ObjectMesh->Vertices)) {
                
                if (HitNormal.Dot(ObjectA.Position - ObjectB.Position) < 0) {
                    HitNormal = HitNormal * -1.0f;
                }
                return true;
            }

            return false;
        }
        
        void BorderCollisionCheck() {
            if (Border == nullptr) return;
            Vector2d HitNormal{};
            if (CheckObjectCollision(*this, *Border, HitNormal)) {
                float Dot = Properties.Velocity.Dot(HitNormal);
                
                if (Dot < 0) {
                    float Restitution = Properties.Restitution;
                    Vector2d Velocity = Properties.Velocity;
                    
                    Properties.Velocity = Velocity - HitNormal * (1.0f + Restitution) * Dot;
                }
            }
        }
};

#endif