/*
Delayed Fade Transition for OBS - Version Básica
Copyright (C) 2025
*/

#include <obs-module.h>

struct delayed_fade_data {
	obs_source_t *source;
	gs_effect_t *effect;
	gs_eparam_t *a_param;
	gs_eparam_t *b_param;
	gs_eparam_t *fade_param;
	uint32_t delay_time;       // Tiempo de espera antes del fade (en ms)
};

static const char *delayed_fade_get_name(void *type_data)
{
	UNUSED_PARAMETER(type_data);
	return obs_module_text("DelayedFade");
}

static void *delayed_fade_create(obs_data_t *settings, obs_source_t *source)
{
	struct delayed_fade_data *fade;
	char *file = obs_module_file("delayed_fade.effect");
	gs_effect_t *effect;

	obs_enter_graphics();
	effect = gs_effect_create_from_file(file, NULL);
	obs_leave_graphics();
	bfree(file);

	if (!effect) {
		blog(LOG_ERROR, "Could not find delayed_fade.effect");
		return NULL;
	}

	fade = bmalloc(sizeof(*fade));
	fade->source = source;
	fade->effect = effect;
	fade->a_param = gs_effect_get_param_by_name(effect, "tex_a");
	fade->b_param = gs_effect_get_param_by_name(effect, "tex_b");
	fade->fade_param = gs_effect_get_param_by_name(effect, "fade_val");
	
	fade->delay_time = (uint32_t)obs_data_get_int(settings, "delay_time");
	
	return fade;
}

static void delayed_fade_destroy(void *data)
{
	struct delayed_fade_data *fade = data;
	
	if (fade->effect) {
		obs_enter_graphics();
		gs_effect_destroy(fade->effect);
		obs_leave_graphics();
	}
	
	bfree(fade);
}

static void delayed_fade_update(void *data, obs_data_t *settings)
{
	struct delayed_fade_data *fade = data;
	
	fade->delay_time = (uint32_t)obs_data_get_int(settings, "delay_time");
}

static obs_properties_t *delayed_fade_properties(void *data)
{
	obs_properties_t *props = obs_properties_create();
	
	obs_properties_add_int_slider(props, "delay_time", 
		obs_module_text("DelayTime"), 0, 5000, 100);
	
	// Información precisa sobre duraciones recomendadas
	obs_properties_add_text(props, "info_text", 
		"CONFIGURACIÓN RECOMENDADA (Delay → Duración OBS):\n"
		"• 500ms delay → 5000ms OBS (500ms pausa + 4500ms fade)\n"
		"• 750ms delay → 6000ms OBS (750ms pausa + 5250ms fade)\n"
		"• 1000ms delay → 6000ms OBS (1000ms pausa + 5000ms fade)\n"
		"• 1500ms delay → 7500ms OBS (1500ms pausa + 6000ms fade)\n"
		"• 2000ms delay → 8000ms OBS (2000ms pausa + 6000ms fade)\n\n"
		"Para delays precisos, use estas duraciones exactas en OBS.", 
		OBS_TEXT_INFO);
	
	UNUSED_PARAMETER(data);
	return props;
}

static void delayed_fade_defaults(obs_data_t *settings)
{
	obs_data_set_default_int(settings, "delay_time", 1000);
}

// Ya no necesitamos función de activación con el nuevo enfoque basado en parámetro t

// Funciones de mezcla de audio con delayed fade
static float mix_a(void *data, float t)
{
	struct delayed_fade_data *fade = data;
	
	// Si delay_time es 0, comportarse como fade normal
	if (fade->delay_time == 0) {
		return 1.0f - t;
	}
	
	// LÓGICA CORREGIDA para delays más precisos:
	// Mapear delay_time directamente a fracciones que representen tiempo real
	
	float delay_ratio;
	
	// Para delay de 1000ms, si el usuario configura 5000ms en OBS,
	// necesitamos que 1000ms sean exactamente 1/5 del tiempo = 20%
	// Para delay de 1000ms, si el usuario configura 6000ms en OBS,
	// necesitamos que 1000ms sean exactamente 1/6 del tiempo = 16.7%
	
	// Estrategia: mapear a fracciones que asuman duraciones comunes
	if (fade->delay_time <= 500) {
		delay_ratio = 0.1f;  // 10% - asumir 5s total para 500ms delay
	} else if (fade->delay_time <= 750) {
		delay_ratio = 0.125f; // 12.5% - asumir 6s total para 750ms delay
	} else if (fade->delay_time <= 1000) {
		delay_ratio = 0.167f; // 16.7% - asumir 6s total para 1000ms delay
	} else if (fade->delay_time <= 1500) {
		delay_ratio = 0.2f;   // 20% - asumir 7.5s total para 1500ms delay
	} else if (fade->delay_time <= 2000) {
		delay_ratio = 0.25f;  // 25% - asumir 8s total para 2000ms delay
	} else if (fade->delay_time <= 3000) {
		delay_ratio = 0.3f;   // 30% - asumir 10s total para 3000ms delay
	} else {
		delay_ratio = 0.35f;  // 35% para delays muy largos
	}
	
	// Si estamos en el período de delay, mantener fuente A al 100%
	if (t < delay_ratio) {
		return 1.0f;
	}
	
	// Después del delay, calcular fade gradual en el tiempo restante
	float fade_progress = (t - delay_ratio) / (1.0f - delay_ratio);
	return 1.0f - fade_progress;
}

static float mix_b(void *data, float t)
{
	struct delayed_fade_data *fade = data;
	
	// Si delay_time es 0, comportarse como fade normal
	if (fade->delay_time == 0) {
		return t;
	}
	
	// Usar la misma lógica de mapeo exacto que mix_a
	float delay_ratio;
	
	if (fade->delay_time <= 500) {
		delay_ratio = 0.1f;   // 10% - asumir 5s total para 500ms delay
	} else if (fade->delay_time <= 750) {
		delay_ratio = 0.125f; // 12.5% - asumir 6s total para 750ms delay
	} else if (fade->delay_time <= 1000) {
		delay_ratio = 0.167f; // 16.7% - asumir 6s total para 1000ms delay
	} else if (fade->delay_time <= 1500) {
		delay_ratio = 0.2f;   // 20% - asumir 7.5s total para 1500ms delay
	} else if (fade->delay_time <= 2000) {
		delay_ratio = 0.25f;  // 25% - asumir 8s total para 2000ms delay
	} else if (fade->delay_time <= 3000) {
		delay_ratio = 0.3f;   // 30% - asumir 10s total para 3000ms delay
	} else {
		delay_ratio = 0.35f;  // 35% para delays muy largos
	}
	
	// Si estamos en el período de delay, sin audio B
	if (t < delay_ratio) {
		return 0.0f;
	}
	
	// Después del delay, calcular fade gradual
	float fade_progress = (t - delay_ratio) / (1.0f - delay_ratio);
	return fade_progress;
}

// Función de audio render mínima - mantiene audio actual
static bool delayed_fade_audio_render(void *data, uint64_t *ts_out,
				struct obs_source_audio_mix *audio_output,
				uint32_t mixers, size_t channels, size_t sample_rate)
{
	struct delayed_fade_data *fade = data;
	return obs_transition_audio_render(fade->source, ts_out, audio_output, mixers, channels, sample_rate, mix_a, mix_b);
}

// Función callback para renderizar la transición
static void delayed_fade_callback(void *data, gs_texture_t *a, gs_texture_t *b, float t, uint32_t cx, uint32_t cy)
{
	if (a || b) {
		struct delayed_fade_data *fade = data;

		float fade_val = 0.0f;

		// Si delay_time es 0, comportarse como fade normal
		if (fade->delay_time == 0) {
			fade_val = t;
		} else {
			// Usar la misma lógica de mapeo exacto que las funciones de audio
			float delay_ratio;
			
			if (fade->delay_time <= 500) {
				delay_ratio = 0.1f;   // 10% - asumir 5s total para 500ms delay
			} else if (fade->delay_time <= 750) {
				delay_ratio = 0.125f; // 12.5% - asumir 6s total para 750ms delay
			} else if (fade->delay_time <= 1000) {
				delay_ratio = 0.167f; // 16.7% - asumir 6s total para 1000ms delay
			} else if (fade->delay_time <= 1500) {
				delay_ratio = 0.2f;   // 20% - asumir 7.5s total para 1500ms delay
			} else if (fade->delay_time <= 2000) {
				delay_ratio = 0.25f;  // 25% - asumir 8s total para 2000ms delay
			} else if (fade->delay_time <= 3000) {
				delay_ratio = 0.3f;   // 30% - asumir 10s total para 3000ms delay
			} else {
				delay_ratio = 0.35f;  // 35% para delays muy largos
			}
			
			// Si estamos en el período de delay, mostrar solo fuente A
			if (t < delay_ratio) {
				fade_val = 0.0f;
			} else {
				// Después del delay, calcular fade gradual
				float fade_progress = (t - delay_ratio) / (1.0f - delay_ratio);
				fade_val = fade_progress;
			}
		}

		// USAR EL MISMO CÓDIGO QUE EL FADE ORIGINAL DE OBS
		const bool previous = gs_framebuffer_srgb_enabled();
		gs_enable_framebuffer_srgb(true);

		const char *tech_name = "Fade";

		if (!a || !b) {
			tech_name = "FadeSingle";
			if (a) {
				gs_effect_set_texture_srgb(fade->a_param, a);
				fade_val = 1.f - fade_val; // Invertir para single texture
			} else {
				gs_effect_set_texture_srgb(fade->a_param, b);
			}
		} else {
			/* texture setters look reversed, but they aren't */
			if (gs_get_color_space() == GS_CS_SRGB) {
				/* users want nonlinear fade */
				gs_effect_set_texture(fade->a_param, a);
				gs_effect_set_texture(fade->b_param, b);
			} else {
				/* nonlinear fade is too wrong, so use linear fade */
				gs_effect_set_texture_srgb(fade->a_param, a);
				gs_effect_set_texture_srgb(fade->b_param, b);
				tech_name = "FadeLinear";
			}
		}

		gs_effect_set_float(fade->fade_param, fade_val);

		while (gs_effect_loop(fade->effect, tech_name))
			gs_draw_sprite(NULL, 0, cx, cy);

		gs_enable_framebuffer_srgb(previous);
	}
}

// Función de video render (basada en OBS fade_video_render)
static void delayed_fade_video_render(void *data, gs_effect_t *effect)
{
	UNUSED_PARAMETER(effect);

	const bool previous = gs_set_linear_srgb(true);

	struct delayed_fade_data *fade = data;
	obs_transition_video_render2(fade->source, delayed_fade_callback, NULL);

	gs_set_linear_srgb(previous);
}

struct obs_source_info delayed_fade_transition = {
	.id = "delayed_fade_transition",
	.type = OBS_SOURCE_TYPE_TRANSITION,
	.get_name = delayed_fade_get_name,
	.create = delayed_fade_create,
	.destroy = delayed_fade_destroy,
	.update = delayed_fade_update,
	.get_properties = delayed_fade_properties,
	.get_defaults = delayed_fade_defaults,
	.audio_render = delayed_fade_audio_render,
	.video_render = delayed_fade_video_render,
};