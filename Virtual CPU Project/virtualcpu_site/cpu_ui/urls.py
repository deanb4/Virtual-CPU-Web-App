from django.urls import path
from . import views

urlpatterns = [
    path('', views.wasm_view, name='wasm_home'),
]
