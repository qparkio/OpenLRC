#pragma once
namespace lrc::resources { class ManagedTextureManager; class ManagedTextureFactory; }
namespace lrc::game {
void BindLiftedManagedTextures(resources::ManagedTextureManager&, resources::ManagedTextureFactory&);
}
