#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

#include <vector>
#include "ICameraObserver.h"

#include <glm/geometric.hpp> //movement

class Camera
{
public:
	Camera();

	void setPerspective(int width, int height);

	void addObserver(ICameraObserver& observer);
	void clearObservers();

	void move(float forward, float sideways, float vertical, double deltaTime); //movement
	void setSpeed(float speed);
	float getSpeed() const;
	void rotate(float deltaX, float deltaY);
	const glm::mat4& getViewMatrix() const { return viewMatrix; }
	const glm::mat4& getProjectionMatrix() const { return projectionMatrix; }

	const glm::vec3& getPosition() const { return eye; }
	const glm::vec3& getDirection() const { return target; }

private:
	glm::mat4 viewMatrix;
	glm::mat4 projectionMatrix;

	glm::vec3 eye{ 0.0f, 0.0f, 3.0f };
	glm::vec3 target{ 0.0f, 0.0f, -1.0f }; 
	glm::vec3 up{ 0.0f, 1.0f, 0.0f };

	std::vector<ICameraObserver*> observers;
	void notifyObservers();

	//roatations
	float alpha = 90.0f; //vertical angle (90° = middle)
	float fi = 270.0f;	//horizontal angle (270° = middle)

	float speed = 3.0f;
};
