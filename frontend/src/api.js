import axios from 'axios';

const API_URL = 'http://localhost:3000/api';

export const getInventory = async () => {
    const res = await axios.get(`${API_URL}/inventory`);
    return res.data;
};

export const addItem = async (item) => {
    const res = await axios.post(`${API_URL}/inventory`, item);
    return res.data;
};

export const deleteItem = async (id) => {
    const res = await axios.delete(`${API_URL}/inventory/${id}`);
    return res.data;
};

export const updateQty = async (id, qty) => {
    const res = await axios.put(`${API_URL}/inventory/${id}/qty`, { qty });
    return res.data;
};

export const updatePrice = async (id, price) => {
    const res = await axios.put(`${API_URL}/inventory/${id}/price`, { price });
    return res.data;
};

export const undoAction = async () => {
    const res = await axios.post(`${API_URL}/inventory/undo`);
    return res.data;
};

export const getRestockQueue = async () => {
    const res = await axios.get(`${API_URL}/restock`);
    return res.data;
};

export const processRestock = async () => {
    const res = await axios.post(`${API_URL}/restock/process`);
    return res.data;
};
