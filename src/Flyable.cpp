#include "Flyable.h"
#include "Globals.h"

using namespace godot;

void Flyable::_bind_methods() {
	// --- Core Guidance ---
	ClassDB::bind_method(D_METHOD("get_despawn_if_cant_hit"), &Flyable::get_despawn_if_cant_hit);
	ClassDB::bind_method(D_METHOD("set_despawn_if_cant_hit", "state"), &Flyable::set_despawn_if_cant_hit);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "despawn_if_cant_hit"), "set_despawn_if_cant_hit", "get_despawn_if_cant_hit");

	ClassDB::bind_method(D_METHOD("get_target_elevation"), &Flyable::get_target_elevation);
	ClassDB::bind_method(D_METHOD("set_target_elevation", "value"), &Flyable::set_target_elevation);
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "target_elevation"), "set_target_elevation", "get_target_elevation");

	// --- Performance & Weight ---
	ClassDB::bind_method(D_METHOD("get_weight"), &Flyable::get_weight);
	ClassDB::bind_method(D_METHOD("set_weight", "value"), &Flyable::set_weight);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "weight"), "set_weight", "get_weight");

	ClassDB::bind_method(D_METHOD("get_turn_rate"), &Flyable::get_turn_rate);
	ClassDB::bind_method(D_METHOD("set_turn_rate", "value"), &Flyable::set_turn_rate);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "turn_rate"), "set_turn_rate", "get_turn_rate");

	ClassDB::bind_method(D_METHOD("get_optimal_turn_speed"), &Flyable::get_optimal_turn_speed);
	ClassDB::bind_method(D_METHOD("set_optimal_turn_speed", "value"), &Flyable::set_optimal_turn_speed);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "optimal_turn_speed"), "set_optimal_turn_speed", "get_optimal_turn_speed");

	// --- Fuel ---
	ClassDB::bind_method(D_METHOD("get_fuel_time"), &Flyable::get_fuel_time);
	ClassDB::bind_method(D_METHOD("set_fuel_time", "value"), &Flyable::set_fuel_time);
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "fuel_time"), "set_fuel_time", "get_fuel_time");

	// --- PID Constants ---
	ClassDB::bind_method(D_METHOD("get_PID_prop_term"), &Flyable::get_PID_prop_term);
	ClassDB::bind_method(D_METHOD("set_PID_prop_term", "value"), &Flyable::set_PID_prop_term);

	ClassDB::bind_method(D_METHOD("get_PID_int_term"), &Flyable::get_PID_int_term);
	ClassDB::bind_method(D_METHOD("set_PID_int_term", "value"), &Flyable::set_PID_int_term);

	ClassDB::bind_method(D_METHOD("get_PID_der_term"), &Flyable::get_PID_der_term);
	ClassDB::bind_method(D_METHOD("set_PID_der_term", "value"), &Flyable::set_PID_der_term);

	// --- Combat ---
	ClassDB::bind_method(D_METHOD("get_proximity_fuze_radius"), &Flyable::get_proximity_fuze_radius);
	ClassDB::bind_method(D_METHOD("set_proximity_fuze_radius", "value"), &Flyable::set_proximity_fuze_radius);
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "proximity_fuze_radius"), "set_proximity_fuze_radius", "get_proximity_fuze_radius");

	// --- Combat Actions ---
	ClassDB::bind_method(D_METHOD("tick", "delta_time"), &Flyable::tick);
	ClassDB::bind_method(D_METHOD("move", "target", "delta_time"), &Flyable::move);
	ClassDB::bind_method(D_METHOD("calculateOptimalFlightPath", "target", "delta_time"), &Flyable::calculateOptimalFlightPath);
}

Flyable::Flyable() {
	this->prevPitchError = 0;
	this->yawIntegral = 0;
	this->prevPitchError = 0;
	this->pitchIntegral = 0;
	this->lastKnownTargetPos = Vector3(0, 0, 0);
}

Flyable::~Flyable() {
	UtilityFunctions::print("deconstructing " + this->get_name());
}

void Flyable::set_despawn_if_cant_hit(bool state) {
	this->despawnIfCantHitTarget = state;
}

void Flyable::set_time_to_destruction(float value) {
	this->timeToDestruction = value;
}

void Flyable::set_maximum_altitude(uint8_t value) {
	this->maximumAltitude = value;
}

void Flyable::set_fuel_time(float value) {
	this->fuelTime = value;
}

void Flyable::set_fuel_weight_per_L(float value) {
	this->fuelWeightPerL = value;
}

void Flyable::set_fuel_flow_rate_L(float value) {
	this->fuelFlowRateL = value;
}

void Flyable::set_wep_timer(uint8_t value) {
	this->wepTimer = value;
}

void Flyable::set_wep_overload(uint8_t value) {
	this->wepOverload = value;
}

void Flyable::set_turn_rate(uint8_t value) {
	this->turnRate = value;
}

void Flyable::set_optimal_turn_speed(uint16_t value) {
	this->optimalTurnSpeed = value;
}

void Flyable::set_lift_coefficent(uint8_t value) {
	this->liftCoefficent = value;
}

void Flyable::set_engine_thrust_output(float value) {
	this->engineThrustOutput = value;
}

void Flyable::set_lift_area_size(float value) {
	this->liftAreaSize = value;
}

void Flyable::set_PID_prop_term(float value) {
	this->PID_prop_term = value;
}

void Flyable::set_PID_int_term(float value) {
	this->PID_int_term = value;
}

void Flyable::set_PID_int_term_limit(float value) {
	this->PID_int_term_limit = value;
}

void Flyable::set_PID_der_term(float value) {
	this->PID_der_term = value;
}

void Flyable::set_integral_error_sum(float value) {
	this->integralErrorSum = value;
}

void Flyable::set_target_elevation(float value) {
	this->targetElevation = value;
}

void Flyable::set_proximity_fuze_radius(float value) {
	this->proximityFuzeRadiusM = value;
}

void Flyable::set_prev_yaw_error(float value) {
	this->prevYawError = value;
}

void Flyable::set_yaw_integral(float value) {
	this->yawIntegral = value;
}

void Flyable::set_prev_pitch_error(float value) {
	this->prevPitchError = value;
}

void Flyable::set_pitch_integral(float value) {
	this->pitchIntegral = value;
}

void Flyable::set_chaff_count(uint8_t value) {
	this->chaffCount = value;
}

void Flyable::set_flare_count(uint8_t value) {
	this->flareCount = value;
}

void Flyable::set_interception_target(MapIcon *object) {
	this->interceptionTarget = object;
}

bool Flyable::toggleEngineShutoffParam() {
	this->canEngineShutoff = !this->canEngineShutoff;
	return this->canEngineShutoff;
}

bool Flyable::toggleEngineShutoffParam(bool newParam) {
	this->canEngineShutoff = newParam;
	return this->canEngineShutoff;
}

bool Flyable::get_despawn_if_cant_hit() {
	return this->despawnIfCantHitTarget;
}

float Flyable::get_time_to_destruction() {
	return this->timeToDestruction;
}

uint8_t Flyable::get_maximum_altitude() {
	return this->maximumAltitude;
}

float Flyable::get_fuel_time() {
	return this->fuelTime;
}

float Flyable::get_fuel_weight_per_L() {
	return this->fuelWeightPerL;
}

float Flyable::get_fuel_float_rate_L() {
	return this->fuelFlowRateL;
}

uint8_t Flyable::get_wep_timer() {
	return this->wepTimer;
}

uint8_t Flyable::get_wep_overload() {
	return this->wepOverload;
}

uint8_t Flyable::get_turn_rate() {
	return this->turnRate;
}

uint16_t Flyable::get_optimal_turn_speed() {
	return this->optimalTurnSpeed;
}

uint8_t Flyable::get_lift_coefficent() {
	return this->liftCoefficent;
}

float Flyable::get_engine_thrust_output() {
	return this->engineThrustOutput;
}

float Flyable::get_lift_area_size() {
	return this->liftAreaSize;
}

float Flyable::get_PID_prop_term() {
	return this->PID_prop_term;
}

float Flyable::get_PID_int_term() {
	return this->PID_int_term;
}

float Flyable::get_PID_int_term_limit() {
	return this->PID_int_term_limit;
}

float Flyable::get_PID_der_term() {
	return this->PID_der_term;
}

float Flyable::get_integral_error_sum() {
	return this->integralErrorSum;
}

float Flyable::get_target_elevation() {
	return this->targetElevation;
}

float Flyable::get_proximity_fuze_radius() {
	return this->proximityFuzeRadiusM;
}

float Flyable::get_prev_yaw_error() {
	return this->prevYawError;
}

float Flyable::get_yaw_integral() {
	return this->yawIntegral;
}

float Flyable::get_prev_pitch_error() {
	return this->prevPitchError;
}

float Flyable::get_pitch_integral() {
	return this->pitchIntegral;
}

uint8_t Flyable::get_chaff_count() {
	return this->chaffCount;
}

uint8_t Flyable::get_flare_count() {
	return this->flareCount;
}

void Flyable::tick(float deltaTime) {
	if (deltaTime <= 0.0f)
		return;

	if (this->get_radar()) {
		this->get_radar()->scan_chunk(this, deltaTime);
	}

	// --- 1. ROTATION AUTHORITY (PID Update) ---
	float currentYawRad = Math::deg_to_rad(this->get_direction());
	float currentPitchRad = Math::deg_to_rad(this->get_pitch());

	if (this->get_move_waypoint() != nullptr) {
		// Calculate the lead point/interception logic
		this->calculateCollisionCourseMarker();

		// Get PID adjustments
		if (this->interceptionTarget != nullptr) {
			Vector2 angleDeltas = calculateOptimalFlightPath(this->interceptionTarget, deltaTime);

			// Apply rotation deltas to current orientation
			currentYawRad += angleDeltas.x;
			currentPitchRad += angleDeltas.y;

			// Clamp pitch to prevent gimbal lock and backward flight
			currentPitchRad = Math::clamp(currentPitchRad, -1.55f, 1.55f);
		}
	}

	// --- 2. ATMOSPHERE & PERFORMANCE LOGIC ---
	float currentSpeed = (float)this->get_speed();
	float currentZ = this->get_z(); // In kilometers
	bool hasFuel = this->fuelTime > 0.0f;

	float currentAltitudeMeters = std::max(0.0f, currentZ * 1000.0f);

	float altitudeRatio = 0.0f;
	if (this->maximumAltitude > 0) {
		altitudeRatio = Math::clamp(currentZ / (float)this->maximumAltitude, 0.0f, 1.0f);
	}

	// Air density decays exponentially based on actual altitude in meters
	float airDensity = SEA_LEVEL_DENSITY * std::expf(-currentAltitudeMeters / 8500.0f);

	// Engine thrust penalty drops on a parabolic curve to 0 at maximum altitude
	float altitudePenalty;

	if (currentZ <= (float)this->maximumAltitude) {
		// We are at or below max altitude.
		float ratio = currentZ / (float)this->maximumAltitude;
		altitudePenalty = 1.0f - (ratio * (1.0f - 0.3f));
	} else {
		// We are above max altitude.
		float overshoot = (currentZ - (float)this->maximumAltitude) / (float)this->maximumAltitude;
		altitudePenalty = Math::clamp(0.3f - (overshoot * 0.25f), 0.05f, 0.3f);
	}
	float effectiveMaxSpeed = (float)this->get_max_speed() * altitudePenalty;
	UtilityFunctions::print("effective maxspeed:", effectiveMaxSpeed, " AltitudePenalty ", altitudePenalty);

	// --- 3. FORCE & FLIGHT DYNAMICS AUTHORITY ---
	float activeThrustOutput = this->engineThrustOutput;
	if (this->wepping) {
		activeThrustOutput *= 1.25f; // Apply a 25% WEP thrust bonus if active
	}

	float forwardAcc = 0.0f;
	if (hasFuel) {
		float engineAcc = calculateImpulseAcceleration(this->get_weight(), activeThrustOutput);

		if (!canEngineShutoff || currentSpeed < effectiveMaxSpeed) {
			forwardAcc += engineAcc * altitudePenalty;
		}

		// Fuel Consumption
		float fuelConsumption = this->fuelFlowRateL * deltaTime;
		this->set_weight(this->get_weight() - (fuelConsumption * this->fuelWeightPerL));
		if (this->get_weight() < 0.0f)
			this->set_weight(0.0f);
		this->fuelTime -= deltaTime;
	} else {
		// Out of fuel: Apply aerodynamic drag proxy
		const float RCS_DRAG_PROXY = 0.0005f;
		forwardAcc -= (currentSpeed * currentSpeed) * (float)this->get_radar_cross_section() * RCS_DRAG_PROXY;
	}

	// Aerodynamic Lift Force (Using liftAreaSize and liftCoefficent properties)
	double liftForce = 0.5 * airDensity * (currentSpeed * currentSpeed) * this->liftAreaSize * (float)this->liftCoefficent;
	double liftAcceleration = liftForce / (this->get_weight() > 0.0f ? this->get_weight() : 1.0f);

	// Decompose gravity forces relative to the aircraft's pitch angle
	// Gravity pulls backwards against our flight path when climbing, and down perpendicular to it
	forwardAcc -= 9.81f * Math::sin(currentPitchRad);
	float verticalAcc = (float)liftAcceleration - (9.81f * Math::cos(currentPitchRad));

	// Hard Ceiling Enforcement: If momentum carries us above max altitude, force a downward pitch acceleration
	if (this->maximumAltitude > 0 && currentZ > (float)this->maximumAltitude) {
		float overshoot = currentZ - (float)this->maximumAltitude;
		verticalAcc -= (9.81f + (overshoot * 15.0f));
	}

	// Apply accumulated forces to Speed and Pitch properties over time
	currentSpeed += forwardAcc * deltaTime;
	if (currentSpeed < 0.0f)
		currentSpeed = 0.0f;
	if (canEngineShutoff && currentSpeed > effectiveMaxSpeed && hasFuel) {
		if (currentPitchRad >= -0.1f) {
			currentSpeed = effectiveMaxSpeed;
		}
	}

	// Vertical forces change our flight path pitch angle (Stall drops nose automatically when lift fails)
	if (currentSpeed > 1.0f) {
		currentPitchRad += (verticalAcc / currentSpeed) * deltaTime;
	} else {
		currentPitchRad -= 1.57f * deltaTime; // Drop nose straight down if completely stalled out
	}
	currentPitchRad = Math::clamp(currentPitchRad, -1.55f, 1.55f);

	// --- 4. TRANSLATION (Position Updates) ---
	float cosPitch = Math::cos(currentPitchRad);
	Vector3 velocity(
			currentSpeed * cosPitch * Math::cos(currentYawRad),
			currentSpeed * cosPitch * Math::sin(currentYawRad),
			currentSpeed * Math::sin(currentPitchRad));

	this->set_x(this->get_x() + velocity.x * deltaTime);
	this->set_y(this->get_y() + velocity.y * deltaTime);
	this->set_z(this->get_z() + (velocity.z / 1000.0f) * deltaTime); // Convert m/s velocity down to km for the Z axis

	// Ground collision
	if (this->get_z() < 0.0f) {
		this->set_z(0.0f);
		if (currentPitchRad < 0.0f)
			currentPitchRad = 0.0f;
		if (!hasFuel)
			currentSpeed = 0.0f;
	}

	// --- 5. STATE SYNCHRONIZATION ---
	this->set_speed((uint16_t)currentSpeed);
	this->set_direction(Math::rad_to_deg(currentYawRad));
	this->set_pitch(Math::rad_to_deg(currentPitchRad));

	// Lifetime management
	if (this->despawnIfCantHitTarget) {
		this->timeToDestruction -= deltaTime;
		if (this->timeToDestruction < 0) {
			this->queue_free();
		}
	}
}

void Flyable::UItick(float deltaTime) {
	GlobalManager::set_ui_name_value(this->get_name());
	GlobalManager::set_ui_xyz_value("X:" + godot::String::num((int)this->get_x()) + " Y:" + godot::String::num((int)this->get_y()) + " Z:" + godot::String::num((int)this->get_z()));
	GlobalManager::set_ui_weight_value(godot::String::num(this->get_weight(), 2));
	GlobalManager::set_ui_thrust_delta_value(godot::String::num(this->calculateImpulseAcceleration(this->get_weight(), this->get_engine_thrust_output()), 2));
	GlobalManager::set_ui_fuel_time_value(godot::String::num(this->get_fuel_time(), 0));
}

void Flyable::move(MapIcon *target, float deltaTime) {
}

void Flyable::avoid_incoming() {
}

void Flyable::engage(Vehicle *target) {
}

Flyable *Flyable::clone() {
	UtilityFunctions::print("Cloning vehicle");
	Flyable *returnValue = memnew(Flyable);

	// map icon
	// returnValue->set_texture(this->get_texture());
	// returnValue->set_region_enabled(this->is_region_enabled());
	// returnValue->set_region_rect(this->get_region_rect());
	// returnValue->set_centered(this->is_centered());
	// returnValue->set_visible(true);
	returnValue->set_name(this->get_name());
	returnValue->set_path(this->get_path());

	// vehicle
	returnValue->set_id(this->get_id());
	UtilityFunctions::print("Cloning Radar");

	returnValue->set_radar(Radar::create_prototype(this->get_radar()->get_id()));
	returnValue->set_max_speed(this->get_max_speed());
	returnValue->set_radar_cross_section(this->get_radar_cross_section());
	returnValue->set_ir_signature(this->get_ir_signature());
	returnValue->set_line_of_sight_detection(this->get_line_of_sight_detection());
	returnValue->set_rwr_detection(this->get_rwr_detection());
	UtilityFunctions::print("Cloning loadout");

	if (this->get_loadout() != nullptr) {
		returnValue->set_loadout(this->get_loadout()->clone());
	} else {
		UtilityFunctions::print("No loadout detected");
		returnValue->set_loadout(nullptr);
	}

	// Flyable Core Stats
	returnValue->set_despawn_if_cant_hit(this->get_despawn_if_cant_hit());
	returnValue->set_time_to_destruction(this->get_time_to_destruction());
	returnValue->set_maximum_altitude(this->get_maximum_altitude());

	// Fuel and Weight
	returnValue->set_fuel_time(this->get_fuel_time());
	returnValue->set_fuel_weight_per_L(this->get_fuel_weight_per_L());
	returnValue->set_fuel_flow_rate_L(this->get_fuel_float_rate_L());
	returnValue->set_weight(this->get_weight());

	// WEP System
	returnValue->set_wep_timer(this->get_wep_timer());
	returnValue->set_wep_overload(this->get_wep_overload());

	// Aerodynamics & Propulsion
	returnValue->set_turn_rate(this->get_turn_rate());
	returnValue->set_optimal_turn_speed(this->get_optimal_turn_speed());
	returnValue->set_lift_coefficent(this->get_lift_coefficent());
	returnValue->set_engine_thrust_output(this->get_engine_thrust_output());

	// PID Constants & Guidance
	returnValue->set_PID_prop_term(this->get_PID_prop_term());
	returnValue->set_PID_int_term(this->get_PID_int_term());
	returnValue->set_PID_der_term(this->get_PID_der_term());
	returnValue->set_PID_int_term_limit(this->get_PID_int_term_limit());
	returnValue->set_integral_error_sum(this->get_integral_error_sum());
	returnValue->set_target_elevation(this->get_target_elevation());

	// Combat & Countermeasures
	returnValue->set_proximity_fuze_radius(this->get_proximity_fuze_radius());
	returnValue->set_chaff_count(this->get_chaff_count());
	returnValue->set_flare_count(this->get_flare_count());

	return returnValue;
}

Vector3 Flyable::getTargetVelocityVector(MapIcon *target) {
	if (!target)
		return Vector3(0, 0, 0);

	float speed = (float)target->get_speed();
	float yaw = Math::deg_to_rad((float)target->get_direction());
	float pitch = Math::deg_to_rad((float)target->get_pitch());

	float horizontalComp = speed * Math::cos(pitch);

	float vx = horizontalComp * Math::cos(yaw);
	float vy = horizontalComp * Math::sin(yaw);
	float vz = speed * Math::sin(pitch);

	return Vector3(vx, vy, vz);
}

uint8_t Flyable::calculateMaximumRange() {
	float currentElevation = get_z();
	float altitudePenalty = 1.0f;
	float dragDecel = 9.81f;

	if (maximumAltitude > 0) {
		float altitudeRatio = Math::clamp(currentElevation / (float)maximumAltitude, 0.0f, 1.0f);
		altitudePenalty = 1.0f - (altitudeRatio * 0.4f);
	}

	float effectiveMaxSpeed = get_max_speed() * altitudePenalty;
	float stallSpeed = (float)optimalTurnSpeed;

	float poweredDistance = effectiveMaxSpeed * fuelTime;

	float coastDistance = 0.0f;
	if (effectiveMaxSpeed > stallSpeed) {
		float coastTime = (effectiveMaxSpeed - stallSpeed) / dragDecel;
		float avgCoastSpeed = (effectiveMaxSpeed + stallSpeed) / 2.0f;
		coastDistance = avgCoastSpeed * coastTime;
	}

	float descentDistance = 0.0f;
	if (currentElevation > 0.0f) {
		float safeLiftCoef = liftCoefficent > 0.0f ? (float)liftCoefficent : 1.0f;
		float descentRate = 50.0f / safeLiftCoef;
		float descentTime = currentElevation / descentRate;

		descentDistance = stallSpeed * descentTime;
	}

	float totalDistance = poweredDistance + coastDistance + descentDistance;
	float scaledDistance = totalDistance / 1000.0f;
	return (uint8_t)Math::clamp(scaledDistance, 0.0f, 255.0f);
}

uint8_t Flyable::calculateMaximumEffectiveRange() {
	float launchElevation = get_z();
	float altitudePenalty = 1.0f;
	float dragDecel = 9.81f;

	if (maximumAltitude > 0) {
		float altitudeRatio = Math::clamp(launchElevation / (float)maximumAltitude, 0.0f, 1.0f);
		altitudePenalty = 1.0f - (altitudeRatio * 0.4f);
	}

	float effectiveMaxSpeed = get_max_speed() * altitudePenalty;
	float stallSpeed = (float)optimalTurnSpeed;

	float poweredDistance = effectiveMaxSpeed * fuelTime;

	float coastDistance = 0.0f;
	if (effectiveMaxSpeed > stallSpeed) {
		float coastTime = (effectiveMaxSpeed - stallSpeed) / dragDecel;
		float avgCoastSpeed = (effectiveMaxSpeed + stallSpeed) / 2.0f;
		coastDistance = avgCoastSpeed * coastTime;
	}

	float totalDistance = poweredDistance + coastDistance;

	float scaledDistance = totalDistance / 1000.0f;
	return (uint8_t)Math::clamp(scaledDistance, 0.0f, 255.0f);
}

float Flyable::calculateImpulseAcceleration(float mass, float thrust) {
	if (mass <= 0.0f)
		return 0.0f;
	return thrust / mass;
}

Vector2 Flyable::calculateOptimalFlightPath(MapIcon *target, float deltaTime) {
    if (deltaTime <= 0.0f) return Vector2(0.0f, 0.0f);

    // --- 1. Target Acquisition ---
    Vector3 targetPos = (target != nullptr) ? Vector3(target->get_x(), target->get_y(), target->get_z()) : this->lastKnownTargetPos;
    if (target != nullptr) this->lastKnownTargetPos = targetPos;

    auto wrapAngle = [](float angle) {
        while (angle > Math_PI) angle -= 2.0f * Math_PI;
        while (angle < -Math_PI) angle += 2.0f * Math_PI;
        return angle;
    };

    // --- 2. Turn Authority ---
    float currentSpeed = (float)this->get_speed();
    float optSpeed = (float)this->optimalTurnSpeed;
    float turnAuthority = (optSpeed > 0.1f) ? ((currentSpeed <= optSpeed) ? (currentSpeed / optSpeed) : (1.0f / Math::pow(currentSpeed / optSpeed, 2.0f))) : 1.0f;
    turnAuthority = Math::clamp(turnAuthority, 0.05f, 1.0f);

    float maxTurnRatePerSec = Math::deg_to_rad((float)this->turnRate * turnAuthority);
    float maxTurnStep = maxTurnRatePerSec * deltaTime;

    // --- 3. Spatial Math ---
    float dx = targetPos.x - this->get_x();
    float dy = targetPos.y - this->get_y();
    float groundDist = Math::max(Math::sqrt(dx * dx + dy * dy), 0.05f);
    float currentYaw = Math::deg_to_rad(this->get_direction());
    float currentPitch = Math::deg_to_rad(this->get_pitch());
    float rawYawError = wrapAngle(Math::atan2(dy, dx) - currentYaw);
    bool isFacingTarget = Math::abs(rawYawError) < (Math_PI / 2.0f);

    // --- 4. Altitude & Physics Prep ---
    float targetZ = targetPos.z;
    if (this->maximumAltitude > 0) targetZ = Math::min(targetZ, (float)this->maximumAltitude - 0.02f);
    
    // Pre-calculate Physics Variables (Used in both Section 5 and 8)
    float airDensity = SEA_LEVEL_DENSITY * std::expf((-this->get_z() * 1000) / 8500.0f);
    float gravityForce = (float)this->get_weight() * 9.81f;
    float dynamicPressureArea = 0.5f * airDensity * (currentSpeed * currentSpeed) * this->liftAreaSize;
    float gravityCompPitch = (dynamicPressureArea > 1.0f) ? Math::clamp(gravityForce / (dynamicPressureArea * 100.0f), 0.0f, 0.5f) : 0.0f;

    // --- 5. Angle Targeting ---
    float desiredPitch = Math::atan2(targetZ - this->get_z(), groundDist);
    if (!isFacingTarget) desiredPitch = 0.0f;
    if (currentSpeed < (optSpeed * 0.17f)) desiredPitch = -0.5f;

    // --- 6. PID Error Calculation ---
    // We remove the gravityComp from the target so the PID doesn't fight the compensation
    float baseTargetPitch = desiredPitch - gravityCompPitch;
    float pitchError = wrapAngle(baseTargetPitch - currentPitch);

    // --- 7. Yaw PID ---
    if ((rawYawError * this->prevYawError <= 0.0f) || (Math::abs(rawYawError) > 0.785f)) this->yawIntegral = 0.0f;
    else this->yawIntegral = Math::clamp(this->yawIntegral + (rawYawError * deltaTime), -this->PID_int_term_limit, this->PID_int_term_limit);
    
    float yawOutputRate = (this->PID_prop_term * rawYawError) + (this->PID_int_term * this->yawIntegral) + (this->PID_der_term * (wrapAngle(rawYawError - this->prevYawError) / deltaTime));
    this->prevYawError = rawYawError;

    // --- 8. Pitch PID ---
    float pitchRateOfChange = wrapAngle(currentPitch - this->prevActualPitch) / deltaTime;
    this->prevActualPitch = currentPitch;

    if (Math::abs(pitchError) > (this->PID_int_term_limit * 2.5f)) this->pitchIntegral = 0.0f;
    else this->pitchIntegral = Math::clamp(this->pitchIntegral + (pitchError * deltaTime), -this->PID_int_term_limit, this->PID_int_term_limit);

    float pidOutput = Math::clamp(this->PID_prop_term * pitchError, -maxTurnRatePerSec, maxTurnRatePerSec) + 
                      (this->PID_int_term * this->pitchIntegral) - 
                      (this->PID_der_term * pitchRateOfChange);

    // Apply Feed-Forward outside the PID loop
    float pitchOutputRate = pidOutput + (gravityCompPitch * 50.0f);

    // --- 9. Output ---
    return Vector2(
        Math::clamp(yawOutputRate * deltaTime, -maxTurnStep, maxTurnStep),
        Math::clamp(pitchOutputRate * deltaTime, -maxTurnStep, maxTurnStep)
    );
}

void Flyable::calculateCollisionCourseMarker() {
	if (!this->interceptionTarget) {
		this->interceptionTarget = memnew(MapIcon);
	}

	if (!this->get_move_waypoint()) {
		if (this->interceptionTarget) {
			memdelete(this->interceptionTarget);
		}
		this->interceptionTarget = nullptr;
		return;
	}

	MapIcon *target = this->get_move_waypoint();
	Vector3 targetPos = Vector3(target->get_x(), target->get_y(), target->get_z());

	UtilityFunctions::print("HardTargetLocation: ", targetPos);
	if (target->get_speed() < 1) {
		UtilityFunctions::print("target not moving");
		this->interceptionTarget->set_x(target->get_x());
		this->interceptionTarget->set_y(target->get_y());
		this->interceptionTarget->set_z(target->get_z());
		return;
	}

	Vector3 myPos = Vector3(get_x(), get_y(), get_z());

	Vector3 targetVel = getTargetVelocityVector(target);
	Vector3 myVel = getTargetVelocityVector(this);

	Vector3 deltaPos = targetPos - myPos;
	float distance = deltaPos.length();

	// object deletion rules for proxy fuzes and waypoints
	if (distance < proximityFuzeRadiusM) {
		// 1. Safety check to ensure the Godot object is still valid in memory
		if (target != nullptr && godot::Object::cast_to<godot::Object>(target) != nullptr) {
			// Store target reference locally and instantly sever the member track
			MapIcon *targetToClean = target;
			target = nullptr;

			// --- 2. If I am a missile / weapon system ---
			if (despawnIfCantHitTarget) {
				// Destroy absolutely whatever the target is (Vehicle, MapIcon, etc.)
				targetToClean->queue_free();

				// Missiles always destroy themselves on impact
				this->queue_free();

				// --- 3. If I am a plane / non-destructive entity ---
			} else {
				Vehicle *vehicleCheck = godot::Object::cast_to<Vehicle>(targetToClean);
				bool isVehicle = (vehicleCheck != nullptr);

				// Planes only destroy waypoints/non-vehicles. Vehicles are left alone.
				if (!isVehicle) {
					targetToClean->queue_free();
					memdelete(this->interceptionTarget);
					this->interceptionTarget = nullptr;
				}
			}
		}
	}

	Vector3 relVel = myVel - targetVel;
	float Vc = relVel.dot(deltaPos.normalized());

	float tti = distance / (Math::max(Vc, 0.1f));

	tti = Math::clamp(tti, 0.0f, 10.0f);

	Vector3 leadPoint = targetPos + (targetVel * tti);

	float gravityDrop = 0.5f * 9.81f * (tti * tti);

	this->interceptionTarget->set_x(leadPoint.x);
	this->interceptionTarget->set_y(leadPoint.y);
	this->interceptionTarget->set_z(leadPoint.z + gravityDrop);
}