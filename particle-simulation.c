#include<stdio.h>

#define NUM_PARTICLES 1
#define ACC_DUE_TO_GRAVITY -9.81

typedef struct{
    float x;
    float y;
}Vector2d;

typedef struct{
    Vector2d particle_position;
    Vector2d particle_velocity;
    float mass;
}Particle;

Particle particle_array[NUM_PARTICLES];

void print_particles(){
    for(int i =0;i < NUM_PARTICLES;i++){
        Particle *p = &particle_array[i];
        printf("particle[%i] position = %.2f %.2f\n",i, p->particle_position.x, p->particle_position.y);
    }
}

void initialize_particles(){
    for(int i = 0;i < NUM_PARTICLES;i++){
        particle_array[i].particle_position = (Vector2d){-8, 57};
        particle_array[i].particle_velocity = (Vector2d){0, 0};
        particle_array[i].mass = 1;
    }
}

Vector2d Force_vector(Particle *p){
    return (Vector2d){0, p->mass*(ACC_DUE_TO_GRAVITY)};
}

void run_simulation()
{
    printf("Running Simulation....\n");

    float total_simulation_time = 10;
    float current_time = 0;
    float dt = 1;

    initialize_particles();
    print_particles();    

    while(current_time < total_simulation_time){

        for(int i = 0;i < NUM_PARTICLES;i++){
            Particle *p = &particle_array[i];
            Vector2d force = Force_vector(p);
            Vector2d accelaration = (Vector2d){force.x/p->mass, force.y/p->mass};
            p->particle_velocity.x += accelaration.x * dt;
            p->particle_velocity.y += accelaration.y * dt;
            //printf("%.2f %.2f\n",p->particle_velocity.x, p->particle_velocity.y);
            p->particle_position.x += p->particle_velocity.x * dt;
            p->particle_position.y += p->particle_velocity.y * dt;
        }

        print_particles();
        current_time = current_time + dt;     
    }
}

int main(){
    
    run_simulation();

    return 0;
}